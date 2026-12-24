#!/usr/bin/env python3
"""Owner side: pair this build's functions with D2R build 93847 (patch 3.3, Iblis-Resurrected) and bring what that
project knew about each one into this repository, so no agent ever needs Iblis-Resurrected itself.

  d2r93847_pairs.py --resurrected PATH --image93847 PATH

  PATH (--resurrected)  an Iblis-Resurrected checkout (names.csv, build/functions.json, build/codex_pairs.json,
                        queue/matched/*/candidate.cpp)
  PATH (--image93847)   its image, game93847_d2rloader_image.pe (sha256 63bb8e77...)

Writes build/d2r93847.json (one record per pair, and "addresses": every 93847 function or global address that
same-code pairs map to one address here) and refs/d2r93847/<VA>.cpp: the 93847 verified source of every
paired function that is still open here, named by this build's VA. survey.py reads the names from the json,
brief.py shows the record, and port93847.py turns the source into a draft for this build.

Methods (each a pair only when it is the clear best on both sides; x64 size ratio 0.6-1.7 for the fuzzy ones):
  same code       identical code once call targets, rip-relative displacements and image addresses are masked (exact)
  callee order    inside a pair with the same number of calls, the n-th calls pair up (high)
  shared callees  calls the same already-paired functions as exactly one 93847 function, Jaccard >= 0.7 (high)
  string          a string literal used by one function in each build (medium: LTCG inlining moves strings into
                  callers, so it is kept only when the callees agree)
  anchored order  between two paired calls inside a pair, equally many unpaired calls pair up in order (medium)
  constants       rare immediates (in at most 8 functions per build) whose weight points at one function (medium)
  caller vote     a 93847 function called by three or more paired functions pairs with the function their 3.4 sides
                  call in at least 70% of them (medium)
Measured by hiding half of the same-code pairs: anchored order 97% right, shared callees and constants 100%; caller
vote 90% (28 of 31) on a fifth of all pairs hidden.
Asserts compile differently in the two builds (93847 calls a per-site lambda, retail calls FOG_DisplayHalt), so the
assert machinery is left out of every comparison. The json holds addresses, names, paths and notes; no bytes.
"""
import argparse, collections, csv, hashlib, json, os, re, shutil, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import capstone
from capstone import x86

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('--resurrected', required=True)
ap.add_argument('--image93847', required=True)
a_ = ap.parse_args()
IR = a_.resurrected
SHA93847 = '63bb8e773f617f1432ebc7a24abea1fd61a4f5453bbb0ab82e0d38729ea602f4'
if sha256(a_.image93847) != SHA93847:
    die('--image93847 is not game93847_d2rloader_image.pe (sha256 %s...)' % SHA93847[:16])

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True
TOP = BASE + 0x5000000
RETAIL_ASSERT = {0x14074FB60, 0x14074FF70, 0x1414E7F88}   # FOG_DisplayHalt, FOG_GetReturnAddress, exit


def analyse(img, funcs, skip):
    """VA -> dict(h=hash of masked code, calls=[in order], strings=set, consts=Counter, size)."""
    starts, out = set(funcs), {}
    for va, size in funcs.items():
        try:
            code = img.read(va - BASE, size)
        except ValueError:
            continue
        norm, calls, strings, consts = bytearray(), [], set(), collections.Counter()
        for ins in md.disasm(code, va):
            b = bytearray(ins.bytes)
            if ins.disp_offset and any(op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RIP for op in ins.operands):
                b[ins.disp_offset:ins.disp_offset + 4] = bytes(4)
                if ins.mnemonic == 'lea':
                    t = ins.address + ins.size + ins.disp - BASE
                    if img.section(t) == '.rdata':
                        s = img.cstr(t, 200)
                        if len(s) >= 4 and all(32 <= ord(ch) < 127 for ch in s):
                            strings.add(s)
            if ins.mnemonic in ('call', 'jmp') and ins.op_str.startswith('0x'):
                t = int(ins.op_str, 16)
                if not va <= t < va + size:
                    o = ins.imm_offset or 1
                    b[o:] = bytes(len(b) - o)
                    if t in starts and t not in skip:
                        calls.append(t)
            for op in ins.operands:
                if op.type == x86.X86_OP_IMM:
                    v = op.imm & 0xFFFFFFFFFFFFFFFF
                    if BASE <= v < TOP and ins.imm_offset:
                        b[ins.imm_offset:] = bytes(len(b) - ins.imm_offset)
                    elif v >= 0x100 and v not in (0xFFFFFFFF, 0xFFFFFFFFFFFFFFFF):
                        consts[v] += 1
            norm += b
        out[va] = dict(h=hashlib.sha1(bytes(norm)).hexdigest(), calls=calls, strings=strings, consts=consts, size=size)
    return out


fa = {int(v, 16): s for v, s, c, *_ in json.load(open(os.path.join(IR, 'build', 'functions.json')))['functions']
      if c != 'middleware'}
fb = {int(v, 16): f['size'] for v, f in functions().items() if f['state'] != 'middleware'}
lam = {int(k, 16) for k in json.load(open(os.path.join(IR, 'build', 'assert_lambdas.json')))['lambdas']}
print('reading both builds ...')
A = analyse(Image(a_.image93847), fa, lam)
B = analyse(Image(settings()['image']), fb, RETAIL_ASSERT)

pair, rpair, how = {}, {}, {}


def add(b, a, why, lo=0.5, hi=2.0):
    if b in pair or a in rpair or b not in B or a not in A:
        return False
    if not lo <= A[a]['size'] / max(B[b]['size'], 1) <= hi:
        return False
    pair[b], rpair[a], how[b] = a, b, why
    return True


def agree(b):
    pc = [t for t in set(B[b]['calls']) if t in pair]
    ca = set(A[pair[b]]['calls'])
    return sum(1 for t in pc if pair[t] in ca), len(pc)


# same code, unique on both sides
ha, hb = collections.defaultdict(list), collections.defaultdict(list)
for k, x in A.items():
    ha[x['h']].append(k)
for k, x in B.items():
    hb[x['h']].append(k)
for h, bs in hb.items():
    if len(bs) == 1 and len(ha.get(h, ())) == 1 and B[bs[0]]['size'] >= 24:
        add(bs[0], ha[h][0], 'same code')
# strings used by one function in each build
sa, sb = collections.defaultdict(set), collections.defaultdict(set)
for k, x in A.items():
    for s in x['strings']:
        sa[s].add(k)
for k, x in B.items():
    for s in x['strings']:
        sb[s].add(k)
votes = collections.defaultdict(collections.Counter)
for s, bs in sb.items():
    if len(bs) == 1 and len(sa.get(s, ())) == 1:
        votes[next(iter(bs))][next(iter(sa[s]))] += 1
for b, c in votes.items():
    if len(c) == 1:
        add(b, next(iter(c)), 'string')
# callee order inside pairs
for _ in range(40):
    g = 0
    for b, a in list(pair.items()):
        D, C = B[b]['calls'], A[a]['calls']
        if D and len(D) == len(C) and all(t not in pair or pair[t] == c for t, c in zip(D, C)):
            g += sum(1 for t, c in zip(D, C) if add(t, c, 'callee order'))
    if not g:
        break
# keep string and callee-order pairs only where the callees agree (or two or more strings say so)
for _ in range(5):
    drop = []
    for b in pair:
        if how[b] == 'same code':
            continue
        ok, n = agree(b)
        if (n >= 2 and ok / n >= 0.6) or (n == 1 and ok == 1) or (n == 0 and how[b] == 'string' and votes[b][pair[b]] >= 2):
            continue
        drop.append(b)
    for b in drop:
        del rpair[pair[b]], pair[b], how[b]
    if not drop:
        break
# fuzzy growth: rare constants, shared callees, anchored order
dfa = collections.Counter(c for x in A.values() for c in x['consts'])
dfb = collections.Counter(c for x in B.values() for c in x['consts'])
inv_a = collections.defaultdict(set)
for k, x in A.items():
    for c in x['consts']:
        if dfa[c] <= 8:
            inv_a[c].add(k)
callers_a = collections.defaultdict(set)
for k, x in A.items():
    for t in set(x['calls']):
        callers_a[t].add(k)
for _ in range(12):
    g = 0
    for b, x in B.items():
        if b in pair:
            continue
        rare = [c for c in x['consts'] if dfb[c] <= 8 and c in inv_a]
        if len(rare) < 2:
            continue
        sc = collections.Counter()
        for c in rare:
            for k in inv_a[c]:
                if k not in rpair:
                    sc[k] += 1 / max(dfa[c], dfb[c])
        if not sc:
            continue
        best = sc.most_common(2)
        total = sum(1 / max(dfa[c], dfb[c]) for c in rare)
        if best[0][1] >= 1.5 and best[0][1] >= 0.6 * total and (len(best) == 1 or best[0][1] >= 2 * best[1][1]):
            g += add(b, best[0][0], 'constants', 0.6, 1.7)
    for b, x in B.items():
        if b in pair:
            continue
        S = {pair[t] for t in set(x['calls']) if t in pair}
        if len(S) < 3:
            continue
        cand = collections.Counter(y for c in S for y in callers_a[c] if y not in rpair)
        if not cand:
            continue
        best = cand.most_common(2)
        k, n = best[0]
        if n / len(S | {c for c in set(A[k]['calls']) if c in rpair}) >= 0.7 and (len(best) == 1 or best[1][1] < n):
            g += add(b, k, 'shared callees', 0.6, 1.7)
    for b, a in list(pair.items()):
        D, C = B[b]['calls'], A[a]['calls']
        i = j = 0
        li = lj = -1
        while i < len(D):
            t = D[i]
            if t in pair and pair[t] in C[j:]:
                k = C.index(pair[t], j)
                ds = [x for x in D[li + 1:i] if x not in pair]
                cs = [x for x in C[lj + 1:k] if x not in rpair]
                if ds and len(ds) == len(cs) and len(set(ds)) == len(ds):
                    g += sum(1 for t2, c2 in zip(ds, cs) if add(t2, c2, 'anchored order', 0.6, 1.7))
                li, lj, j = i, k, k + 1
            i += 1
    if not g:
        break

# caller vote: a 93847 function called from three or more paired functions pairs with the unpaired function that
# the 3.4 sides call in at least 70% of those pairs, twice as often as any other (held out: 28 of 31 right)
for _ in range(10):
    callers = collections.defaultdict(list)
    for b, a in pair.items():
        for c in set(A[a]['calls']):
            callers[c].append(b)
    found = {}
    for c, bs in callers.items():
        if c in rpair or len(bs) < 3 or c not in A:
            continue
        sc = collections.Counter(t for b in bs for t in set(B[b]['calls']) if t not in pair)
        if not sc:
            continue
        best = sc.most_common(2)
        t, k = best[0]
        if k >= 3 and k >= 0.7 * len(bs) and (len(best) == 1 or k >= 2 * best[1][1]) \
                and 0.4 <= B[t]['size'] / max(A[c]['size'], 1) <= 2.5:
            found.setdefault(t, []).append(c)
    g = sum(1 for t, cs in found.items() if len(cs) == 1 and add(t, cs[0], 'caller vote', 0.4, 2.5))
    if not g:
        break

# compiled, last so the methods above give the same pairs with or without it: 93847's verified source compiled with
# this build's compiler gives this function's code, exactly or by a clear margin (tools/d2r93847_compiled.py; both
# 100% right on the 411 verified functions already paired). Where it contradicts a fuzzy pair, it wins.
cj = os.path.join(ROOT, 'build', 'd2r93847_compiled.json')
replaced = 0
verified_ints = None
if os.path.exists(cj):
    res = {k: r for k, r in json.load(open(cj))['results'].items() if r['status'] in ('pair', 'similar')}
    claims = collections.Counter(r['va'] for r in res.values())
    mverified = {int(d, 16) for d in os.listdir(os.path.join(IR, 'queue', 'matched'))}
    for va93, r in sorted(res.items()):
        if claims[r['va']] > 1:         # twins in 93847 (the same code twice): which one this is cannot be told
            continue
        b, a = int(r['va'], 16), int(va93, 16)
        if b not in B or a not in A or pair.get(b) == a:
            continue
        old = [x for x in (b if b in pair else None, rpair.get(a)) if x is not None]
        # an exact pair, or one whose 93847 side is verified too (then the two 93847 functions are twins), stays
        if any(how[x] == 'same code' or pair[x] in mverified for x in old):
            continue
        for x in set(old):
            del rpair[pair[x]], pair[x], how[x]
            replaced += 1
        add(b, a, 'compiled' if r['status'] == 'pair' else 'compiled-similar', 0.3, 3.0)
    print('compiled pairs: %d (%d fuzzy pairs they contradicted replaced)'
          % (sum(1 for h in how.values() if h.startswith('compiled')), replaced))

# addresses: in a same-code pair both builds have the same instructions, so every call target and rip-relative
# reference lines up; a 93847 address that always lands on the same address here is mapped (globals and callees)
def targets(img, va, size):
    out = []
    for ins in md.disasm(img.read(va - BASE, size), va):
        if ins.mnemonic.startswith(('call', 'j')) and ins.op_str.startswith('0x'):
            t = int(ins.op_str, 16)
            out.append(t if not va <= t < va + size else None)
        elif ins.disp_offset and any(op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RIP for op in ins.operands):
            out.append(ins.address + ins.size + ins.disp)
        else:
            out.append(None)
    return out


img_a, img_b = Image(a_.image93847), Image(settings()['image'])
seen = collections.defaultdict(set)
for b, a in pair.items():
    if how[b] not in ('same code', 'compiled'):
        continue
    ta, tb = targets(img_a, a, A[a]['size']), targets(img_b, b, B[b]['size'])
    if len(ta) != len(tb):
        continue
    for x, y in zip(ta, tb):
        if x is not None and y is not None:
            seen[x].add(y)
for b, a in pair.items():
    seen[a].add(b)
addr_map = {va_key(x): va_key(next(iter(ys))) for x, ys in seen.items() if len(ys) == 1}
print('addresses mapped through same-code pairs: %d (%d conflicting dropped)'
      % (len(addr_map), sum(1 for ys in seen.values() if len(ys) > 1)))

# what Iblis-Resurrected knew about each paired function
def defined_name(src, va):
    """The name of the function defined under this VA's marker: the marker sits directly above the definition (the
    same address in a header comment is skipped)."""
    lines = src.splitlines()
    for i, line in enumerate(lines[:-1]):
        if not re.match(r'^//\s*0x0*%s\s*$' % va[2:].lstrip('0'), line, re.I):
            continue
        code = []
        for l in lines[i + 1:i + 6]:
            t = l.strip()
            if not t or t.startswith('//'):
                break
            code.append(t)
            if '(' in t:
                break
        m = re.search(r'([A-Za-z_~][\w:~]*)\s*\(', ' '.join(code))
        if m:
            return m.group(1)
    return None


CONF = {'same code': 'exact', 'compiled': 'exact', 'callee order': 'high', 'shared callees': 'high',
        'compiled-similar': 'high'}
irn = {r['address']: r for r in csv.DictReader(open(os.path.join(IR, 'names.csv')))}
irc = {}
cp = json.load(open(os.path.join(IR, 'build', 'codex_pairs.json')))
for q in (cp['pairs'] if isinstance(cp, dict) else cp):
    irc[q['va']] = q
mdir = os.path.join(IR, 'queue', 'matched')
verified = {va_key(d): os.path.join(mdir, d, 'candidate.cpp') for d in os.listdir(mdir)
            if os.path.exists(os.path.join(mdir, d, 'candidate.cpp'))}
st = queue_state()
refs = os.path.join(ROOT, 'refs', 'd2r93847')
if os.path.isdir(refs):
    shutil.rmtree(refs)
os.makedirs(refs)
records = []
for b, a in sorted(pair.items()):
    vb, va = va_key(b), va_key(a)
    r = irn.get(va, {})
    rec = dict(va=vb, va93847=va, method=how[b], confidence=CONF.get(how[b], 'medium'))
    name = r.get('name') if r.get('source') not in (None, '', 'placeholder') else None
    if va in verified:
        src = open(verified[va], errors='replace').read()
        fname = defined_name(src, va)
        if fname and 'sub_' not in fname and not re.search(r'[0-9A-Fa-f]{9}', fname) and not name:
            name = fname
            r = dict(r, source='inferred', evidence='verified')
        if st.get(vb, (None,))[0] not in ('matched', 'submitted'):
            shutil.copy(verified[va], os.path.join(refs, short(vb) + '.cpp'))
            rec['source93847'] = 'refs/d2r93847/%s.cpp' % short(vb)
        rec['verified93847'] = True
    if name:
        rec.update(name=name, name_source=r.get('source', ''), name_evidence=r.get('evidence', ''))
    for k in ('module', 'file', 'note'):
        if r.get(k):
            rec[k] = r[k]
    if va in irc:
        q = irc[va]
        rec['codex'] = dict(va=q['codex'], name=q.get('codex_name', ''), file=q.get('codex_file', ''), method=q['method'])
    records.append(rec)
# helpers a ported source calls that have no function here (LTCG inlined them, or they are not paired yet) but that
# 93847 verified: their source, so a port can define them inline
inline_dir = os.path.join(refs, 'inline')
os.makedirs(inline_dir)
inline = {}
known_here = set(addr_map) | {va_key(a) for a in rpair}
for rec in records:
    if not rec.get('source93847'):
        continue
    for h in re.findall(r'//\s*0x([0-9A-Fa-f]{9,16})\b', open(os.path.join(ROOT, rec['source93847'])).read()):
        v = va_key(h)
        if v not in known_here and v in verified and v not in inline:
            shutil.copy(verified[v], os.path.join(inline_dir, short(v) + '.cpp'))
            inline[v] = 'refs/d2r93847/inline/%s.cpp' % short(v)
print('93847 bodies of unpaired helpers that ported sources call: %d (refs/d2r93847/inline/)' % len(inline))
# every other verified 93847 source: no function here is known to be it (inlined everywhere, changed beyond the
# methods above, or gone), but it is verified work, so it is kept here with what helps recognise it: its name, file,
# string literals, and the addresses here of the functions and globals it uses (a candidate calls the same ones)
unp_dir = os.path.join(refs, 'unpaired')
os.makedirs(unp_dir)
exported = {r['va93847'] for r in records if r.get('verified93847')} | set(inline)
known_all = dict(addr_map)
known_all.update({va_key(a): va_key(b) for a, b in rpair.items()})
unpaired = []
for v, path in sorted(verified.items()):
    if v in exported:
        continue
    src = open(path, errors='replace').read()
    shutil.copy(path, os.path.join(unp_dir, short(v) + '.cpp'))
    r = irn.get(v, {})
    rec = dict(va93847=v, source='refs/d2r93847/unpaired/%s.cpp' % short(v))
    fname = defined_name(src, v)
    name = r.get('name') if r.get('source') not in (None, '', 'placeholder') else None
    if not name and fname and 'sub_' not in fname and not re.search(r'[0-9A-Fa-f]{9}', fname):
        name = fname
    if name:
        rec['name'] = name
    for k in ('module', 'file'):
        if r.get(k):
            rec[k] = r[k]
    strs = sorted(set(re.findall(r'"((?:[^"\\\n]|\\.){4,80})"', src)))[:6]
    if strs:
        rec['strings'] = strs
    uses = sorted({known_all[va_key(h)] for h in re.findall(r'//\s*0x([0-9A-Fa-f]{9,16})\b', src)
                   if va_key(h) in known_all and va_key(h) != v})
    if uses:
        rec['uses_here'] = uses
    unpaired.append(rec)
print('other verified 93847 sources, kept in refs/d2r93847/unpaired/: %d (%d named, %d using known addresses)'
      % (len(unpaired), sum('name' in u for u in unpaired), sum('uses_here' in u for u in unpaired)))
json.dump(dict(note='Functions of this build paired with D2R build 93847 (patch 3.3, Iblis-Resurrected), and what that '
                    'project knew about each: name, source file, notes, its Iblis-Codex pair, and its verified source '
                    '(refs/d2r93847/, for functions still open here). Made by tools/d2r93847_pairs.py; confidence: '
                    'exact (same code), high (callee order, shared callees), medium (string, anchored order, constants).',
               addresses=addr_map,
               inline_bodies=inline,
               unpaired=unpaired,
               image93847_sha256=SHA93847, resurrected_commit=os.popen('git -C "%s" rev-parse --short HEAD' % IR).read().strip(),
               pairs=records), open(os.path.join(ROOT, 'build', 'd2r93847.json'), 'w'), indent=0)
c = collections.Counter(r['method'] for r in records)
print('pairs: %d %s' % (len(records), dict(c)))
print('with a name %d, a file %d, a note %d, a Codex pair %d; 93847 sources copied for open functions: %d'
      % tuple(sum(1 for r in records if k in r) for k in ('name', 'file', 'note', 'codex', 'source93847')))
