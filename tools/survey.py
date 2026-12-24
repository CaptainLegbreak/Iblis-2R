#!/usr/bin/env python3
"""Owner side: survey the image and write the repo's function tables. Re-run when the survey rules change; it never
touches queue/ (claims, attempts and matches survive a re-survey).

  survey.py                 write build/functions.json, build/units.json, build/protected.json, build/missing.json,
                            names.csv and the
                            stub tree under Source/ (files no verified function has filled in yet)
  survey.py --no-stubs      tables only

What it finds:
  functions    every root .pdata entry with the chained entries after it (MSVC splits one function's unwind data
               into a root and continuations); its length runs from the root's start to the last continuation's end.
               The 170-odd continuations that sit elsewhere are listed in functions.json "fragments".
  protected    Arxan's anti-tamper code woven into a function after compiling: junk bytes behind opaque predicates
               (`xchg cl,cl; jno ...`) or bytes on a reachable path that decode to no instruction. No compiler makes
               those bytes, so these are not targets (state `protected`); build/protected.json says why for each.
               Zero-filled pages are their own state, missing (below).
  missing      some 4 KB code pages of the image are all zeros: the image has no code there. Every function that
               touches one (all of it, or part) has bytes nobody can compare against: state `missing`, never claimed,
               listed with its pages in build/missing.json. An image with those pages filled in brings them back on
               the next survey.
  files        the retail build keeps few of Blizzard's source paths (its asserts are compiled out), but every one it
               keeps names a file: `Source\\D2Client\\src\\UI\\trade.cpp` is Source/D2Client/UI/trade.cpp. A function
               that loads a path is in that file; a run of functions between two of the same file, with nothing else
               attributed between them, is that file too (the linker keeps an object's functions together).
  names        build/curated_names.csv (set by hand), then what names.csv already has, then the Microsoft runtime's
               symbols (build/library_functions.json), then Iblis-Codex's names for paired functions
               (build/codex_pairs.json, with Codex's tier), then D2R 93847's names for functions paired with it
               exactly or with high confidence (build/d2r93847.json, which also gives the file when the path
               evidence here gives none); everything else is sub_<VA>.
  leaves       a function that never touches the stack has no .pdata entry: direct call targets inside no other
               function are added, their length decoded up to the last ret or jmp. So are functions only reached
               through a pointer, when they are 16-byte aligned and in no other function: a rip-relative lea of a
               .text address (`lea rcx, dtor; jmp atexit` registers a destructor) and the code pointers in .rdata
               (vtables, callback tables). The decoded image keeps those pointers at the base it ran at
               (runtime_base(): the load config's security cookie pointer against the cookie the /GS code reads).
  libraries    paths under contrib\\ and package_cache\\ (FMOD, Granny, bgs-sdk, bsNetwork, Botan) and NVIDIA's NGX
               mark third-party code the same way: state `middleware`, never claimed. The Microsoft runtime is found
               by identity instead (tools/library_identity.py, which needs the compiler).
  funclets     catch blocks, unwind actions and __try filters/finally blocks are emitted with their parent and
               gathered by the linker in .text$x: each is listed as a fragment of its parent, never a function of its
               own (read from the parent's FH4/FH3 and scope tables, Image.funclets).
               A function whose funclet the runtime identity names is the runtime's too: state `middleware`.
  curated      build/curated_states.json: states the owner set by hand, each with its reason, for what detection
               misses (Arxan code the scan does not see, runtime leftovers library_identity cannot place). They win
               over the detected state, and the reason becomes the function's note.

The tables hold addresses, lengths, names and paths only: no game bytes.
"""
import argparse, bisect, collections, csv, json, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import capstone
from capstone import x86

JUNK = re.compile(rb'\x86[\xc0\xc9\xd2\xdb\xe4\xed\xf6\xff][\x70-\x7f]')     # xchg r8,r8 (same register) then a jcc
PATH = re.compile(r'(?:^|[\\/])(?:Source|src)[\\/](\w+)[\\/]src[\\/](.+\.(?:cpp|c))$', re.I)
LIBS = [  # (marker in the path, library name)
    (r'contrib[\\/]fmod', 'FMOD'), (r'contrib[\\/]granny', 'Granny'), (r'package_cache[\\/]bgs-sdk', 'bgs-sdk'),
    (r'package_cache[\\/]bsNetwork', 'bsNetwork'), (r'package_cache[\\/]botan', 'Botan'), (r'libdev/NGX', 'NVIDIA NGX'),
    (r'package_cache[\\/]protobuf', 'protobuf'), (r'contrib[\\/]popcorn', 'PopcornFX'), (r'package_cache[\\/](\w[\w.-]*)', None),
    (r'contrib[\\/](\w[\w.-]*)', None),
]
FILL_GAP = 48       # at most this many functions between two of the same file to fill the run between them


def proto_function_names():
    """va -> names.csv fields of every function the generated protobuf sources name."""
    p = os.path.join(ROOT, 'build', 'proto_names.json')
    if not os.path.exists(p):
        return {}
    d = json.load(open(p))
    out = {}
    for va, e in d['functions'].items():
        m = d['messages'].get(e.get('message') or '')
        name = e.get('name') or (e['cls'] + "::`scalar deleting destructor'" if e.get('cls') else None)
        if name:
            row = dict(name=name, source='blizzard', evidence='generated-source')
            if m and m.get('file', '').endswith('.proto'):
                row['note'] = 'Source/Proto/%s.pb.cc' % m['file'][:-6]
            out[va_key(va)] = row
    return out


def roots(img):
    img.unwind(0)
    P, S = img._pdata, img._pstarts
    out, covered = [], set()
    for s in S:
        if img.chain_parent(P[s][2]) is not None:
            continue
        ch = img.unwind_chain(s)
        covered.update(e[0] for e in ch)
        out.append((s, ch[-1][1] - s, len(ch)))
    frags = []
    for s in S:
        if s not in covered:
            r = s
            while img.chain_parent(P[r][2]) is not None:
                r = img.chain_parent(P[r][2])
            frags.append((s, P[s][1] - s, r))
    return out, frags


def funclets_to_fragments(img, fns):
    """Funclets are compiled with their parent and placed by the linker in .text$x, away from it: they have .pdata
    entries of their own but are no function anyone can write. Each becomes a fragment of its parent (Image.funclets
    reads the parent's EH or __try tables; a funclet identical code folding shared between parents goes with the
    lowest one; a funclet of a funclet goes with the outermost parent). match.py compares a funclet when the parent's
    tables lead to it."""
    parent = {}
    for s, n, _ in fns:
        for f, _kind in img.funclets(s):
            if f not in parent or s < parent[f]:
                parent[f] = s
    def outer(f):
        seen = set()
        while f in parent and f not in seen:
            seen.add(f)
            f = parent[f]
        return f
    keep, frags = [], []
    for s, n, nchain in fns:
        if s in parent:
            frags.append((s, n, outer(s)))
        else:
            keep.append((s, n, nchain))
    return keep, frags


def scan(img, fns):
    """Per function: protected? (reason), and the .rdata strings it loads with a rip-relative lea."""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True
    starts = {s for s, _, _ in fns}
    rd = next(s for s in img.secs if s[0] == '.rdata')
    prot, strs, targets = {}, collections.defaultdict(list), set()
    tx = next(x for x in img.secs if x[0] == '.text')
    for s, n, _ in fns:
        code = img.read(s, n)
        why = []
        k = len(JUNK.findall(code))
        if k:
            why.append('%d opaque-predicate junk site(s)' % k)
        seen, work, invalid = set(), [s], 0
        while work and len(seen) < 40000:
            a = work.pop()
            while s <= a < s + n and a not in seen:
                seen.add(a)
                ins = next(md.disasm(code[a - s:a - s + 16], BASE + a, 1), None)
                if ins is None:
                    invalid += 1
                    break
                m = ins.mnemonic
                if m in ('ret', 'int3', 'ud2'):
                    break
                if m == 'call' and ins.operands and ins.operands[0].type == x86.X86_OP_IMM:
                    targets.add(ins.operands[0].imm - BASE)
                if m.startswith('j') or m.startswith('loop'):
                    op = ins.operands[0] if ins.operands else None
                    if op is not None and op.type == x86.X86_OP_IMM and s <= op.imm - BASE < s + n:
                        work.append(op.imm - BASE)
                    if m == 'jmp':
                        break
                elif m == 'lea' and ins.operands[1].type == x86.X86_OP_MEM and ins.operands[1].mem.base == x86.X86_REG_RIP:
                    t = a + ins.size + ins.operands[1].mem.disp
                    if tx[1] <= t < tx[1] + tx[2] and t % 16 == 0:
                        ADDRESS_TAKEN.add(t)     # a function reached through a pointer (atexit, callbacks)
                    if rd[1] <= t < rd[1] + rd[2]:
                        st = img.cstr(t, 300)
                        if len(st) >= 4 and all(32 <= ord(c) < 127 for c in st):
                            strs[s].append(st)
                a += ins.size
        if invalid:
            why.append('%d reachable byte run(s) that decode to no instruction' % invalid)
        if why:
            prot[s] = '; '.join(why)
    return prot, strs, targets


ADDRESS_TAKEN = set()


def runtime_base(img):
    """The base the decoded image ran at, which its absolute pointers still hold: the load config's SecurityCookie
    pointer minus the RVA of the cookie the /GS prologues read (mov rax, [rip+X]; xor rax, rsp). None if unknown."""
    lc_rva = img.dirs[10][0]
    if not lc_rva:
        return None
    cookie = struct.unpack('<Q', img.read(lc_rva + 0x58, 8))[0]
    tx = next(x for x in img.secs if x[0] == '.text')
    code = img.read(tx[1], tx[2])
    c = collections.Counter()
    for m in re.finditer(rb'\x48\x8b\x05(....)\x48\x33\xc4', code, re.S):
        c[tx[1] + m.start() + 7 + struct.unpack('<i', m.group(1))[0]] += 1
    if not c:
        return None
    base = cookie - c.most_common(1)[0][0]
    return base if base % 0x10000 == 0 else None


def code_pointers(img):
    """16-byte-aligned .text addresses stored as 8-byte pointers in .rdata (vtables, callback tables), at the image
    base or at the base the image ran at."""
    tx = next(x for x in img.secs if x[0] == '.text')
    rd = next(x for x in img.secs if x[0] == '.rdata')
    bases = {BASE} | ({runtime_base(img)} - {None})
    data = img.read(rd[1], rd[2] - rd[2] % 8)
    out = set()
    for (v,) in struct.iter_unpack('<Q', data):
        for b in bases:
            t = v - b
            if tx[1] <= t < tx[1] + tx[2] and t % 16 == 0:
                out.add(t)
    return out


def leaves(img, fns, targets):
    """Functions with no .pdata entry (a leaf that never touches the stack needs none): direct call targets that fall
    in no root function. Length: decoded from the start to the ret or jmp after which no branch of its own leads on."""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True
    starts = sorted(s for s, _, _ in fns)
    ends = {s: s + n for s, n, _ in fns}
    tx = next(x for x in img.secs if x[0] == '.text')
    out = []
    for t in sorted(targets):
        if not tx[1] <= t < tx[1] + tx[2]:
            continue
        i = bisect.bisect_right(starts, t) - 1
        if i >= 0 and t < ends[starts[i]]:
            continue
        limit = starts[i + 1] if i + 1 < len(starts) else tx[1] + tx[2]
        code = img.read(t, min(limit - t, 4096))
        far, end = t, None
        for ins in md.disasm(code, t):
            a = ins.address
            if ins.mnemonic.startswith('j') and ins.operands and ins.operands[0].type == x86.X86_OP_IMM:
                if t <= ins.operands[0].imm < t + len(code):
                    far = max(far, ins.operands[0].imm)
            if ins.mnemonic in ('ret', 'jmp') and a + ins.size > far:
                end = a + ins.size
                break
            if ins.mnemonic in ('int3', 'ud2'):
                break
        if end and (out == [] or out[-1][0] + out[-1][1] <= t):
            out.append((t, end - t))
    return out


def library_of(path):
    for pat, name in LIBS:
        m = re.search(pat, path, re.I)
        if m:
            return name or m.group(1)
    return None


def source_of(path):
    """'D:\\...\\Source\\D2Client\\src\\UI\\trade.cpp' -> ('D2Client', 'D2Client\\src\\UI\\trade.cpp', 'Source/D2Client/UI/trade.cpp')."""
    m = PATH.search(path)
    if not m:
        return None
    mod, rest = m.group(1), m.group(2).replace('/', '\\')
    return mod, '%s\\src\\%s' % (mod, rest), 'Source/%s/%s' % (mod, rest.replace('\\', '/'))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--no-stubs', action='store_true')
    a = ap.parse_args()
    img = Image(settings()['image'])
    if sha256(settings()['image']) != CFG['image']['sha256']:
        die('the image in your settings is not the one build/config.json names')
    fns, frags = roots(img)
    print('functions: %d root entries, %d bytes; %d stray continuations' % (len(fns), sum(n for _, n, _ in fns), len(frags)))
    fns, fl = funclets_to_fragments(img, fns)
    frags += fl
    print('funclets (catch, unwind, __try filter and finally blocks, kept with their parent): %d, %d bytes'
          % (len(fl), sum(n for _, n, _ in fl)))
    # funclets are decoded too: what they call (a destructor, a free) is a call target like any other
    prot, strs, targets = scan(img, fns + [(f, n, 1) for f, n, _ in fl])
    prot = {}      # the Release program of 91923 has no anti-tamper code; what scan() sees are tables between instructions
    print('protected (Arxan): %d functions, %d bytes' % (len(prot), sum(n for s, n, _ in fns if s in prot)))
    rb = runtime_base(img)
    ptrs = code_pointers(img)
    print('runtime base of the decoded image: %s; code pointers in .rdata: %d; address-taken by lea: %d'
          % ('0x%X' % rb if rb else 'unknown', len(ptrs), len(ADDRESS_TAKEN)))
    lv = leaves(img, fns, targets)
    # functions reached only through a pointer come second: a direct call target keeps its place, and the next known
    # start bounds each decode
    lv += leaves(img, fns + [(t, n, 0) for t, n in lv], (ptrs | ADDRESS_TAKEN) - targets)
    lv.sort()
    print('leaf functions (no .pdata; call targets, address-taken or in a code pointer table): %d, %d bytes'
          % (len(lv), sum(n for _, n in lv)))
    fns = sorted(fns + [(t, n, 0) for t, n in lv])
    tx = next(x for x in img.secs if x[0] == '.text')
    zero = {p for p in range(tx[1] & ~0xFFF, tx[1] + tx[2], 0x1000) if img.read(p, 0x1000) == bytes(0x1000)}
    missing, partial = {}, {}
    for s_, n_, _ in fns:
        pg = {p for p in range(s_ & ~0xFFF, s_ + n_, 0x1000)} & zero
        if pg:
            missing[s_] = sorted(pg)
            continue
        # part of a page: a run of 64 or more zero bytes inside the function's code (tables after the code hold at most
        # a few dozen; compiled code never has such a run)
        runs = [(m.start(), len(m.group())) for m in re.finditer(rb'\x00{64,}', img.read(s_, n_))]
        if runs and False:      # this image has all its pages: a run of zeros here is an array
            missing[s_] = sorted({(s_ + o) & ~0xFFF for o, _ in runs})
            partial[s_] = runs
    print('missing (zero-filled pages): %d pages, %d functions touch them (%d entirely inside)'
          % (len(zero), len(missing), sum(1 for s_, n_, _ in fns if s_ in missing and
                                           all(p in zero for p in range(s_ & ~0xFFF, s_ + n_, 0x1000)))))

    # direct evidence: a function loads a source path
    lib, src = {}, {}
    for s, ss in strs.items():
        for st in ss:
            if not re.search(r'\.(cpp|c)$', st, re.I):
                continue
            L = library_of(st)
            if L:
                lib[s] = L
                continue
            so = source_of(st)
            if so:
                src[s] = so
    order = [s for s, _, _ in fns]
    idx = {s: i for i, s in enumerate(order)}

    def fill(tag):
        """Runs between two functions with the same tag and nothing else tagged between them take that tag."""
        out = dict(tag)
        marked = sorted(idx[s] for s in tag)
        for i, j in zip(marked, marked[1:]):
            if 1 < j - i <= FILL_GAP and tag[order[i]] == tag[order[j]]:
                between = order[i + 1:j]
                if not any(b in lib or b in src for b in between):
                    for b in between:
                        out.setdefault(b, tag[order[i]])
        return out

    libf, srcf = fill(lib), fill(src)
    for s in list(srcf):
        if s in libf:
            del srcf[s]
    print('library code by path: %d direct, %d with the runs between' % (len(lib), len(libf)))
    print('game files by path: %d functions direct, %d with the runs between, %d files'
          % (len(src), len(srcf), len({v[2] for v in srcf.values()})))

    # names: keep what names.csv already has for a VA (curated or verified), else a placeholder
    old = {}
    # build/curated_names.csv: names the owner set by hand, with their evidence; they win over everything
    curated = {}
    if os.path.exists(os.path.join(ROOT, 'build', 'curated_names.csv')):
        curated = {r['address']: r for r in csv.DictReader(open(os.path.join(ROOT, 'build', 'curated_names.csv')))}
    # build/curated_states.json: states the owner set by hand, with a reason; they win over detection
    cstates = {}
    cpath = os.path.join(ROOT, 'build', 'curated_states.json')
    if os.path.exists(cpath):
        cstates = {va_key(k): v for k, v in json.load(open(cpath))['functions'].items()}
        bad = [k for k, v in cstates.items() if v.get('state') not in ('protected', 'middleware', 'missing')]
        if bad:
            die('build/curated_states.json: only protected, middleware and missing may be set (%s)' % ', '.join(bad))
    if os.path.exists(os.path.join(ROOT, 'names.csv')):
        for r in csv.DictReader(open(os.path.join(ROOT, 'names.csv'))):
            if r['source'] != 'placeholder' or r.get('note'):
                old[r['address']] = r
    # the Microsoft runtime found by identity (tools/library_identity.py): library code under the runtime's names
    runtime = {}
    lp = os.path.join(ROOT, 'build', 'library_functions.json')
    if os.path.exists(lp):
        for r in json.load(open(lp))['functions']:
            runtime[r['va']] = r
    # a function whose funclet the runtime identity named is the runtime's too (its catch/unwind/__finally block is
    # in a runtime object): libcpmt's locale facets, UCRT's stdio and getenv, vcruntime's SE translator
    rt_parent = {}
    for s_, n_, _ in fns:
        for f_, kind_ in img.funclets(s_):
            r_ = runtime.get(va_key(f_ + BASE))
            if r_:
                rt_parent[s_] = r_
                break
    print('functions that own a runtime funclet (state middleware): %d' % len(rt_parent))
    # Iblis-Codex's names for the paired functions (tools/codex_pairs.py), with Codex's tier
    codex = {}
    cp = os.path.join(ROOT, 'build', 'codex_pairs.json')
    cx = os.path.expanduser(os.environ.get('IBLIS_CODEX', '~/refs/Iblis-Codex'))
    if os.path.exists(cp) and os.path.exists(os.path.join(cx, 'names.csv')):
        tier = {int(r['address'], 16): r['source'] for r in csv.DictReader(open(os.path.join(cx, 'names.csv')))}
        for q in json.load(open(cp))['pairs']:
            codex[q['va']] = dict(name=q['codex_name'].split('@')[0].lstrip('?'), source=tier.get(int(q['codex'], 16), 'inferred'),
                                  evidence='codex-' + q['method'].replace(' ', '-'),
                                  note='Iblis-Codex %s %s' % (q['codex'], q['codex_file']))
    # D2R 93847's names and files for functions paired with it (tools/d2r93847_pairs.py): exact and high pairs only;
    # medium ones are hints in the brief
    b93847 = {}
    bp = os.path.join(ROOT, 'build', 'd2r93847.json')
    if os.path.exists(bp):
        for q in json.load(open(bp))['pairs']:
            if q['confidence'] in ('exact', 'high'):
                b93847[q['va']] = q
    # Blizzard's own names, from the generated protobuf sources (Source/Proto/README.md, build/proto_names.json)
    generated = proto_function_names()
    rows, table, units = [], [], collections.defaultdict(list)
    for s, n, nchain in fns:
        va = va_key(s + BASE)
        o = curated.get(va) or old.get(va, {})
        if o.get('evidence', '').startswith('d2r93847-') and not b93847.get(va, {}).get('name'):
            o = {}      # a 93847 name the pairs no longer give
        if va in runtime and not o:
            o = dict(name=undecorate_base(runtime[va]['symbol']), source='library', evidence='runtime-identity',
                     module='MSVC runtime', note='%s %s' % (runtime[va]['lib'], runtime[va]['obj']))
        elif va in codex and (not o or o.get('evidence', '').startswith(('codex-', 'd2r93847-'))):
            o = codex[va]
        elif va in b93847 and b93847[va].get('name') and (not o or o.get('source', 'placeholder') == 'placeholder'
                                                           or o.get('evidence', '').startswith('d2r93847-')):
            q = b93847[va]
            keep = o.get('note', '') if o.get('source', 'placeholder') == 'placeholder' else ''
            o = dict(name=q['name'], source=q.get('name_source') or 'inferred',
                     evidence='d2r93847-' + q['method'].replace(' ', '-'), module=q.get('module', ''),
                     file=q.get('file', ''), note=keep or 'D2R 93847 %s' % q['va93847'])
        if va in generated and va not in curated and o.get('source') != 'library':
            o = dict(o, **generated[va])
        if va in b93847 and not o.get('file') and b93847[va].get('file'):
            o = dict(o, file=b93847[va]['file'], module=o.get('module') or b93847[va].get('module', ''))
        name = o.get('name') or 'sub_' + va[2:]
        source = o.get('source', 'placeholder')
        if s in missing:
            state = 'missing'
        elif s in prot:
            state = 'protected'
        elif s in libf or va in runtime or o.get('source') == 'library':
            state = 'middleware'
        elif s in rt_parent:
            state = 'middleware'
            o = dict(o, note=o.get('note') or 'Microsoft runtime: owns the funclet %s (%s %s)'
                     % (undecorate_base(rt_parent[s]['symbol']), rt_parent[s]['lib'], rt_parent[s]['obj']))
        elif n == 6 and img.read(s, 2) == b'\xff\x25':
            state = 'middleware'        # a linker import thunk (jmp [__imp_X]): made by link.exe, not compiled
            o = dict(o, note=o.get('note') or 'linker import thunk (jmp through an import slot)')
        elif s in srcf:
            state = 'named' if source != 'placeholder' else 'stub'
        else:
            state = 'named_unfiled' if source != 'placeholder' else 'unattributed'
        module = srcf[s][0] if s in srcf else (libf[s] if s in libf else o.get('module', ''))
        file = srcf[s][2] if s in srcf else o.get('file', '')
        note = o.get('note', '')
        if s in partial:
            note = 'missing: %d byte(s) of zeros inside the code' % sum(n_ for _, n_ in partial[s])
        elif s in missing:
            note = 'missing: %d zero-filled page(s) in the image' % len(missing[s])
        elif s in prot and not note:
            note = 'Arxan: ' + prot[s]
        if va in cstates:
            state, note = cstates[va]['state'], cstates[va]['reason']
            if state == 'protected':
                prot[s] = cstates[va]['reason']
        table.append([va, n, state] + ([name] if source != 'placeholder' else ['leaf'] if not nchain else []))
        rows.append(dict(address=va, name=name, source=source, evidence=o.get('evidence', ''), module=module,
                         file=file, note=note))
        if s in srcf:
            units[srcf[s][2]].append(dict(va=va, length=n, name=name, blizzard_path=srcf[s][1], module=srcf[s][0]))

    json.dump(dict(image=CFG['image']['sha256'], note='[va, length, state(, name)] for every root function; '
                   'fragments: [va, length, root va] continuations that are not contiguous with their root',
                   functions=table, fragments=[[va_key(s + BASE), n, va_key(r + BASE)] for s, n, r in frags]),
              open(os.path.join(ROOT, 'build', 'functions.json'), 'w'), separators=(',', ':'))
    with open(os.path.join(ROOT, 'names.csv'), 'w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=['address', 'name', 'source', 'evidence', 'module', 'file', 'note'])
        w.writeheader()
        w.writerows(rows)
    json.dump(dict(units=[dict(file=f, module=fs[0]['module'], blizzard_path=fs[0]['blizzard_path'],
                               functions=[{k: x[k] for k in ('va', 'length', 'name')} for x in fs])
                          for f, fs in sorted(units.items())]),
              open(os.path.join(ROOT, 'build', 'units.json'), 'w'), indent=1)
    json.dump(dict(note='Functions Arxan instrumented: not compiler output, never claimed. The reason is what '
                        'survey.py saw.',
                   functions={va_key(s + BASE): r for s, r in sorted(prot.items())},
                   libraries=dict(collections.Counter(libf.values()))),
              open(os.path.join(ROOT, 'build', 'protected.json'), 'w'), indent=1)
    json.dump(dict(note='Code pages that are all zeros in the image, and every function that touches one. Not targets '
                        'until an image with those pages filled in is surveyed (tools/survey.py).',
                   pages=[va_key(p + BASE) for p in sorted(zero)],
                   functions={va_key(s_ + BASE): dict(length=dict((x, y) for x, y, _ in fns)[s_],
                                                     zero_runs=[[va_key(s_ + o + BASE), n_] for o, n_ in partial.get(s_, [])],
                                                     pages=[va_key(p + BASE) for p in pg],
                                                     whole=all(p in zero for p in range(s_ & ~0xFFF, s_ + dict((x, y) for x, y, _ in fns)[s_], 0x1000)))
                              for s_, pg in sorted(missing.items())}),
              open(os.path.join(ROOT, 'build', 'missing.json'), 'w'), indent=1)
    states = collections.Counter(t[2] for t in table)
    CFG['stats'] = dict(total_functions=len(table), code_bytes=sum(t[1] for t in table), stray_continuations=len(frags),
                        functions_with_source_file=len(srcf), source_files=len(units), states=dict(sorted(states.items())))
    # write back only what the survey owns (stats), over the file as it stands now: build/config.json also holds
    # hand-set settings (toolchain directives, their allow lists and notes) that other commits may have changed
    # since this run loaded it
    cfg_path = os.path.join(ROOT, 'build', 'config.json')
    current = json.load(open(cfg_path))
    current['stats'] = CFG['stats']
    json.dump(current, open(cfg_path, 'w'), indent=1)
    print('states:', dict(states))
    if not a.no_stubs:
        write_stubs(units)


def write_stubs(units):
    n = 0
    for f, fs in units.items():
        p = os.path.join(ROOT, f)
        if os.path.exists(p) and '// STATUS: stub' not in open(p, errors='replace').read():
            continue        # a reconstructed file: source_tree.py owns it now
        os.makedirs(os.path.dirname(p), exist_ok=True)
        out = ['// %s' % fs[0]['blizzard_path'],
               '// D2R build 91923 - %d functions, %s bytes' % (len(fs), format(sum(x['length'] for x in fs), ',')),
               '//', '// STATUS: stub - addresses and sizes only, no reconstruction yet', '']
        for x in fs:
            out += ['// %s' % x['va'], '// %s - %d bytes' % (x['name'], x['length']), 'void %s()' % x['name'],
                    '{', '    // TODO', '}', '']
        open(p, 'w').write('\n'.join(out))
        n += 1
    print('stubs: %d files' % n)


if __name__ == '__main__':
    main()
