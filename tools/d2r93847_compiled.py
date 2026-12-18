#!/usr/bin/env python3
"""Owner side: find this build's address of 93847's verified functions by compiling them.

  d2r93847_compiled.py --resurrected PATH [--limit N] [--batch N]

Every function Iblis-Resurrected verified in build 93847 that build/d2r93847.json has not paired is ported the way
port93847.py ports a draft (addresses moved where the pairs know them, `#line` dropped, so D2_ASSERT is retail here),
compiled with this build's compiler and flags, and its code compared with every function of this image once
relocations are masked on both sides (rip-relative displacements, call and tail-call targets, absolute addresses),
after removing the argument setups LTCG dropped (tools/ltcg.py), as match.py does. A function whose masked code is
the same as exactly one function here, of the same size, is a pair: the same source compiles to the same code here.

Writes build/d2r93847_compiled.json (93847 VA -> this build's VA, plus what did not compile or match). The pairs
are taken in by tools/d2r93847_pairs.py (method "compiled", confidence exact), which then exports their sources like
any other pair. Resumable: units already compiled (work/_d2r93847_compiled/) are not compiled again.
"""
import difflib, argparse, collections, hashlib, json, os, re, shutil, struct, subprocess, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import capstone
from capstone import x86
import numpy as np
import ltcg

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('--resurrected', required=True)
ap.add_argument('--limit', type=int, default=0, help='only the first N sources (a trial run)')
ap.add_argument('--stride', type=int, default=1, help='every Nth source only (a sample)')
ap.add_argument('--validate', action='store_true', help='run on the already-paired 93847 functions instead and '
                'report how often each method finds the known pair (writes nothing to build/)')
ap.add_argument('--batch', type=int, default=48, help='units per compiler call')
a_ = ap.parse_args()
IR = a_.resurrected

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True
TOP = BASE + 0x5000000
OUT = os.path.join(ROOT, 'build', 'd2r93847_compiled.json')
TMP = os.path.join(WORK, '_d2r93847_compiled')
os.makedirs(TMP, exist_ok=True)

db = json.load(open(os.path.join(ROOT, 'build', 'd2r93847.json')))
here = dict(db.get('addresses', {}))
here.update({r['va93847']: r['va'] for r in db['pairs']})
paired93 = {r['va93847'] for r in db['pairs']}
mdir = os.path.join(IR, 'queue', 'matched')
todo = sorted(va_key(d) for d in os.listdir(mdir)
              if os.path.exists(os.path.join(mdir, d, 'candidate.cpp')) and (va_key(d) in paired93) == a_.validate)
KNOWN = {r['va93847']: r['va'] for r in db['pairs']}
if a_.validate:
    OUT = os.path.join(TMP, 'validate.json')
    for v in todo:          # the function's own pair must not be known, or the source would name its own address
        here.pop(v, None)
todo = todo[::a_.stride]
if a_.limit:
    todo = todo[:a_.limit]
print('93847 verified sources with no pair here: %d' % len(todo))


def port(va93):
    """The 93847 source with addresses moved to this build where known (unknown ones keep a non-address marker)."""
    text = open(os.path.join(mdir, short(va93), 'candidate.cpp'), errors='replace').read()
    out = []
    for line in text.splitlines():
        if re.match(r'\s*#\s*line\b', line):
            continue
        def rm(m):
            old = va_key(m.group(2))
            if old == va93:
                return m.group(1) + '0xTARGET'
            return m.group(1) + (here[old] if old in here else 'UNPAIRED_' + old[2:])
        out.append(re.sub(r'(//\s*)0x([0-9A-Fa-f]{9,16})\b', rm, line))
    return '\n'.join(out) + '\n'


def target_name(src):
    lines = src.splitlines()
    for i, line in enumerate(lines):
        if line.strip() == '// 0xTARGET':
            for nxt in lines[i + 1:i + 6]:
                t = nxt.strip()
                if t and not t.startswith('//') and not t.startswith('#'):
                    m = re.search(r'([A-Za-z_~][\w:~]*)\s*\(', t)
                    return m.group(1) if m else None
    return None


# ---------------------------------------------------------------- this image, masked as d2r93847_pairs.py masks it
NDIM = 512


def features(mnems):
    v = np.zeros(NDIM, dtype=np.float32)
    for a, b in zip(['^'] + mnems, mnems):
        v[hash((a, b)) % NDIM] += 1
    n = np.linalg.norm(v)
    return v / n if n else v


DIAG = []
FEAT = dict(vas=[], sizes=[], vecs=[], mnems=[], calls=[])


def masked_image():
    img = Image(settings()['image'])
    index = collections.defaultdict(list)
    for v, f in functions().items():
        if f['state'] == 'middleware':
            continue
        va, size = int(v, 16), f['size']
        try:
            code = img.read(va - BASE, size)
        except ValueError:
            continue
        norm = bytearray()
        mn, calls = [], set()
        for ins in md.disasm(code, va):
            mn.append(ins.mnemonic)
            if ins.mnemonic in ('call', 'jmp') and ins.op_str.startswith('0x'):
                calls.add(int(ins.op_str, 16))
            b = bytearray(ins.bytes)
            if ins.disp_offset and any(op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RIP for op in ins.operands):
                b[ins.disp_offset:ins.disp_offset + 4] = bytes(4)
            if ins.mnemonic in ('call', 'jmp') and ins.op_str.startswith('0x'):
                t = int(ins.op_str, 16)
                if not va <= t < va + size:
                    o = ins.imm_offset or 1
                    b[o:] = bytes(len(b) - o)
            for op in ins.operands:
                if op.type == x86.X86_OP_IMM and BASE <= (op.imm & 0xFFFFFFFFFFFFFFFF) < TOP and ins.imm_offset:
                    b[ins.imm_offset:] = bytes(len(b) - ins.imm_offset)
            norm += b
        index[(len(norm), hashlib.sha1(bytes(norm)).hexdigest())].append(v)
        FEAT['vas'].append(v); FEAT['sizes'].append(size); FEAT['mnems'].append(mn); FEAT['calls'].append(calls)
        FEAT['vecs'].append(features(mn))
    FEAT['sizes'] = np.array(FEAT['sizes']); FEAT['vecs'] = np.stack(FEAT['vecs'])
    return index


def fuzzy(obj, fsym, refs_here):
    """The clearly closest function here by instruction sequence (size within 0.8-1.25), or None. refs_here: the
    addresses this build knows for the source's callees; the candidate must call all of them that are functions."""
    sec, start, end = obj.extent(fsym)
    mn = [i.mnemonic for i in md.disasm(sec['data'][start:end], 0)]
    while mn and mn[-1] == 'int3':
        mn.pop()
    if len(mn) < 12:
        return None
    size = end - start
    ok = np.nonzero((FEAT['sizes'] >= size * 0.8) & (FEAT['sizes'] <= size * 1.25))[0]
    if not len(ok):
        return None
    sims = FEAT['vecs'][ok] @ features(mn)
    top = ok[np.argsort(-sims)[:6]]
    known = {v for v in refs_here if v in FUNC_STARTS}
    scored = []
    for i in top:
        if known and not known <= FEAT['calls'][i]:
            continue
        r = difflib.SequenceMatcher(None, mn, FEAT['mnems'][i], autojunk=False).ratio()
        scored.append((r, FEAT['vas'][i]))
    scored.sort(reverse=True)
    if not scored:
        return None
    r1 = scored[0][0]
    r2 = scored[1][0] if len(scored) > 1 else 0
    need = 0.90 if known else 0.97
    rec = dict(va=scored[0][1], ratio=round(r1, 3), runner_up=round(r2, 3), callees_checked=len(known))
    if r1 >= need and r1 - r2 >= 0.08:
        return rec
    DIAG.append(rec)
    return None


def masked_obj(obj, fsym):
    """The function's code with every relocated field zeroed (the same fields the image side zeroes)."""
    sec, start, end = obj.extent(fsym)
    data = bytearray(sec['data'][start:end])
    for off, idx, kind in sec['relocs']:
        if start <= off < end:
            n = REL_SIZE.get(kind, 4)
            data[off - start:off - start + n] = bytes(n)
    # instructions after the last ret/jmp that are padding (int3) are not part of the image's function size
    insns = list(md.disasm(bytes(data), 0))
    last = 0
    for ins in insns:
        if ins.mnemonic != 'int3':
            last = ins.address + ins.size
    return bytes(data[:last])


IMG = Image(settings()['image'])
RELX = {'REL32': 0, 'REL32_1': 1, 'REL32_2': 2, 'REL32_3': 3, 'REL32_4': 4, 'REL32_5': 5}


def agreement(obj, fsym, va_here, marker_for):
    """(agree, disagree): for each relocation in the function whose symbol has a known address in this build, whether
    the candidate's code at the same offset reaches that address."""
    sec, start, end = obj.extent(fsym)
    ok = bad = 0
    for off, idx, kind in sec['relocs']:
        if not start <= off < end or kind not in RELX:
            continue
        want = marker_for(obj.symbols[idx])
        if not want:
            continue
        addend = struct.unpack_from('<i', sec['data'], off)[0]
        at = int(va_here, 16) + (off - start)
        disp = struct.unpack_from('<i', IMG.read(at - BASE, 4))[0]
        got = at + 4 + RELX[kind] + disp - addend
        if got == want:
            ok += 1
        else:
            bad += 1
    return ok, bad


def compile_batch(units):
    """units: [(va93, path)]. Compiles them in one cl call per language standard; returns {va93: obj path or None}."""
    s = settings()
    wine = s.get('runner') == 'wine'
    p = (lambda x: 'Z:' + os.path.abspath(x).replace('/', '\\')) if wine else os.path.abspath
    res = {}
    groups = collections.defaultdict(list)
    for va93, path in units:
        groups[unit_standard(path)].append((va93, path))
    for std, us in groups.items():
        outdir = os.path.join(TMP, 'obj') + os.sep
        os.makedirs(outdir, exist_ok=True)
        args = flags() + (['/std:' + std] if std else []) + ['/I' + p(os.path.join(ROOT, 'Source', 'Include')),
                                                             '/Fo' + p(outdir) + ('\\' if wine else '')]
        args += [p(path) for _, path in us]
        if wine:
            env = {'HOME': os.path.expanduser('~'), 'PATH': '/usr/bin:/bin', 'WINEDEBUG': '-all',
                   'WINEPREFIX': s.get('wineprefix', os.path.expanduser('~/.wine'))}
            cmd = [s.get('wine', 'wine'), s['cl']] + args
        else:
            env, cmd = dict(os.environ), [s['cl']] + args
        if s.get('include'):
            env['INCLUDE'] = ';'.join(s['include'])
        subprocess.run(cmd, cwd=TMP, env=env, capture_output=True, text=True, errors='replace')
        for va93, path in us:
            o = os.path.join(outdir, os.path.splitext(os.path.basename(path))[0] + '.obj')
            res[va93] = o if os.path.exists(o) else None
    return res


prev = json.load(open(OUT)) if os.path.exists(OUT) else {}
done = dict(prev.get('results', {}))
print('indexing this image ...')
t0 = time.time()
index = masked_image()
print('  %d functions in %.0fs' % (sum(len(v) for v in index.values()), time.time() - t0))
drops = ltcg.table()
FUNC_STARTS = {int(v, 16) for v in functions()}

pending = [v for v in todo if v not in done]
print('to compile: %d (already done: %d)' % (len(pending), len(todo) - len(pending)))
t0 = time.time()
for b0 in range(0, len(pending), a_.batch):
    chunk = pending[b0:b0 + a_.batch]
    units = []
    for va93 in chunk:
        src = port(va93)
        name = target_name(src)
        if not name:
            done[va93] = dict(status='no target')
            continue
        path = os.path.join(TMP, 'u_%s.cpp' % short(va93))
        open(path, 'w').write(src)
        units.append((va93, path, name))
    objs = compile_batch([(v, p) for v, p, _ in units])
    for va93, path, name in units:
        o = objs.get(va93)
        if not o:
            done[va93] = dict(status='compile error')
            continue
        obj = Obj(o)
        funcs = obj.functions()
        f = [s for s in funcs if undecorate_base(s['name']) == name] or \
            [s for s in funcs if undecorate_base(s['name']).split('::')[-1] == name.split('::')[-1]]
        if not f:
            done[va93] = dict(status='not in object')
            os.remove(o)
            continue
        refs = markers(path)[1]
        def marker_for(sym, refs=refs):
            v = refs.get(undecorate_base(sym['name']))
            return v
        code = masked_obj(obj, f[0])
        hits = set(index.get((len(code), hashlib.sha1(code).hexdigest()), []))
        try:
            o2, recs = ltcg.strip(obj, f[0], marker_for, drops)
        except Exception:
            o2, recs = None, []
        if o2 is not None and recs:
            f2 = [s for s in o2.functions() if s['name'] == f[0]['name']]
            if f2:
                c2 = masked_obj(o2, f2[0])
                hits |= set(index.get((len(c2), hashlib.sha1(c2).hexdigest()), []))
        if len(hits) > 1:
            # the relocations decide: the candidate whose calls and references reach every address the source knows
            scored = [(agreement(obj, f[0], h, marker_for), h) for h in hits]
            good = [(ok, h) for (ok, bad), h in scored if bad == 0]
            best = max((ok for ok, _ in good), default=0)
            top = [h for ok, h in good if ok == best]
            if best > 0 and len(top) == 1:
                hits = {top[0]}
        if len(hits) == 1:
            h = next(iter(hits))
            ok, bad = agreement(obj, f[0], h, marker_for)
            done[va93] = dict(status='pair' if bad == 0 else 'conflict', va=h, refs_agree=ok, refs_disagree=bad)
        elif hits:
            done[va93] = dict(status='ambiguous', candidates=sorted(hits)[:8])
        else:
            fz = fuzzy(obj, f[0], set(refs.values()))
            n0 = len(DIAG)
            fz = fuzzy(obj, f[0], set(refs.values()))
            done[va93] = dict(status='similar', **fz) if fz else dict(status='no match', **(DIAG[-1] if len(DIAG) > n0 else {}))
        os.remove(o)
    n = b0 + len(chunk)
    c = collections.Counter(r['status'] for r in done.values())
    print('%d/%d  %.0fs  %s' % (n, len(pending), time.time() - t0, dict(c)), flush=True)
    json.dump(dict(note='93847 verified functions placed here by compiling their source with this build\'s compiler '
                        '(tools/d2r93847_compiled.py); "pair" results become exact pairs in build/d2r93847.json.',
                   results=dict(sorted(done.items()))), open(OUT, 'w'), indent=0)

c = collections.Counter(r['status'] for r in done.values())
print('done: %s' % dict(c))
if a_.validate:
    for st in ('pair', 'similar'):
        rs = [(k, r) for k, r in done.items() if r['status'] == st]
        right = sum(r['va'] == KNOWN.get(k) for k, r in rs)
        print('%s: %d found, %d right' % (st, len(rs), right))
