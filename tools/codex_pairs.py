#!/usr/bin/env python3
"""Pair D2R functions with their Iblis-Codex (1.14d) counterparts and write build/codex_pairs.json.

  codex_pairs.py [--codex PATH]      PATH: an Iblis-Codex checkout (default ~/refs/Iblis-Codex)

Methods, measured against the functions whose 1.14d identity is known:
  name             the D2R function's name is already known (curated or verified) and Codex has it once (high)
  string set       two or more strings each used by at most three functions per side, clear best overlap (high)
  assert line      same file, first assert line aligned down the file with a slowly changing drift (medium: 44 of 46 right on held-out names)
  string           a string literal used by exactly one function in each codebase pins the pair (high confidence)
  (each call-graph pair must fit D2R's assert file and a plausible x64/x86 size ratio)
  callee order     inside a known pair with the same number of calls, the n-th call of each side is a pair (medium)
  shared callees   an unpaired function calling the same known functions as exactly one Codex function (medium)

Function order inside a source file is not preserved between 1.14d and D2R, and size, branch and constant statistics
do not tell small functions apart (tried: the right function ranked 3rd to 135th), so those are not used. The file
holds addresses, names and the method only; brief.py shows the Codex source of a paired function.
"""
import argparse, collections, csv, json, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import capstone

ap = argparse.ArgumentParser()
ap.add_argument('--codex', default=os.path.expanduser('~/refs/Iblis-Codex'))
a = ap.parse_args()
CODEX = a.codex
if not os.path.isdir(os.path.join(CODEX, 'Source')):
    die('no Iblis-Codex checkout at %s: git clone https://github.com/CaptainLegbreak/Iblis-Codex %s' % (CODEX, CODEX))
MARK = re.compile(r'^//\s*0x([0-9A-Fa-f]{6,16})\s*$')
def stem(f):
    return re.sub(r'_[0-9a-f]{8}$', '', os.path.splitext(f.split('/')[-1])[0].lower())


LAMBDA = bytes.fromhex('4889542410 4c89442418 4c894c2420')


def function_text(lines, i):
    depth, started, body = 0, False, []
    for line in lines[i:]:
        body.append(line)
        code = re.sub(r'//.*|"(?:\\.|[^"\\])*"', '', line)
        depth += code.count('{') - code.count('}')
        started = started or '{' in code
        if started and depth <= 0:
            return '\n'.join(body)
        if not started and line.rstrip().endswith(';'):
            return None
    return None


def unescape(s):
    try:
        return s.encode('latin1').decode('unicode_escape')
    except Exception:
        return s


def codex_functions():
    """Codex address -> dict(calls=[callee addresses in source order], strings=set, file)."""
    names = {int(r['address'], 16): r['name'] for r in csv.DictReader(open(os.path.join(CODEX, 'names.csv')))}
    byname = collections.defaultdict(set)
    for addr, n in names.items():
        byname[n.split('@')[0].lstrip('?')].add(addr)
    out = {}
    for u in json.load(open(os.path.join(CODEX, 'build', 'units.json')))['units']:
        path = os.path.join(CODEX, u['file'])
        if not os.path.exists(path):
            continue
        lines = open(path, errors='replace').read().splitlines()
        for i, line in enumerate(lines):
            m = MARK.match(line)
            if not m:
                continue
            body = function_text(lines, i + 1)
            if not body:
                continue
            inner = re.sub(r'//.*', '', body.split('{', 1)[-1])
            strings = {unescape(s) for s in re.findall(r'"((?:\\.|[^"\\]){4,})"', inner)}
            nostr = re.sub(r'"(?:\\.|[^"\\])*"', '', inner)
            calls = [next(iter(byname[n])) for n in re.findall(r'\b([A-Za-z_]\w*)\s*\(', nostr)
                     if n in byname and len(byname[n]) == 1]
            alines = [int(x) for x in re.findall(r'\b[A-Z0-9_]*ASSERT[A-Z0-9_]*\s*\((?:[^;]*?),\s*(\d+)\s*\)\s*;', inner)]
            ln = next((f['length'] for f in u['functions'] if int(f['va'], 16) == int(m.group(1), 16)), 0)
            out[int(m.group(1), 16)] = dict(calls=calls, strings=strings, file=u['file'], length=ln, alines=alines)
    return out, names


def assert_site(img, lam):
    """(file stem, line) of a D2_ASSERT lambda's static site record, or None."""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    for i in md.disasm(img.read(lam - BASE, 40), lam):
        if i.mnemonic == 'lea' and 'rip +' in i.op_str:
            site = i.address + i.size + int(i.op_str.split('rip + ')[1].rstrip(']'), 16)
            try:
                f, line = struct.unpack('<QI', img.read(site - BASE, 12))
                return stem(img.cstr(f - BASE).replace('\\', '/')), line
            except (ValueError, struct.error):
                continue
    return None


def d2r_functions(img):
    """D2R address -> dict(calls=[targets in order; None for a D2RLoader-redirected call], strings=set)."""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    funcs = functions()
    starts = {int(v, 16) for v in funcs}
    maho = next(((va, va + max(vs, rs)) for n, va, vs, rp, rs in img.secs if n == '.maho'), (0, 0))
    out = {}
    for v, f in funcs.items():
        va = int(v, 16)
        if f['state'] == 'middleware':
            continue
        try:
            code = img.read(va - BASE, f['size'])
        except ValueError:
            continue
        if code[:15] == LAMBDA:
            continue
        calls, strings, asserts = [], set(), []
        for ins in md.disasm(code, va):
            if ins.mnemonic in ('call', 'jmp') and ins.op_str.startswith('0x'):
                t = int(ins.op_str, 16)
                if t in starts and not (va <= t < va + f['size']):
                    try:
                        if img.read(t - BASE, 15) != LAMBDA:
                            calls.append(t)
                        else:
                            site = assert_site(img, t)
                            if site:
                                asserts.append(site)
                    except ValueError:
                        pass
                elif maho[0] <= t - BASE < maho[1]:
                    calls.append(None)
            elif ins.mnemonic == 'lea' and 'rip' in ins.op_str:
                m = re.search(r'rip ([+-]) (0x[0-9a-f]+)', ins.op_str)
                if not m:  # e.g. `lea reg, [rip]` with no displacement (seen in the recovered pages)
                    continue
                t = ins.address + ins.size + int(m.group(2), 16) * (1 if m.group(1) == '+' else -1) - BASE
                if img.section(t) == '.rdata':
                    s = img.cstr(t, 200)
                    if len(s) >= 4 and all(32 <= ord(ch) < 127 for ch in s):
                        strings.add(s)
        out[va] = dict(calls=calls, strings=strings, size=f['size'], asserts=asserts)
    return out


img = Image(settings()['image'])
cx, cnames = codex_functions()
d2r = d2r_functions(img)
pair, rpair, how = {}, {}, {}


known = {int(r['address'], 16): r['name'] for r in csv.DictReader(open(os.path.join(ROOT, 'names.csv')))
         if r.get('evidence', r['source']) in ('classic-curated', 'historical-registry-sample', 'verified')}
for q in ('matched', 'submitted'):
    for d in os.listdir(os.path.join(ROOT, 'queue', q)) if os.path.isdir(os.path.join(ROOT, 'queue', q)) else []:
        src = os.path.join(ROOT, 'queue', q, d, 'candidate.cpp')
        if os.path.exists(src):
            m = re.search(r'^//\s*0x0*%s\s*\n[^(]*?\b(\w+)\s*\(' % d, open(src).read(), re.M | re.I)
            if m and not m.group(1).startswith('sub_'):
                known[int(d, 16)] = m.group(1)
# the file D2R's own asserts name (names.csv `file`), where it is a .cpp
dfile = {int(r['address'], 16): stem(r['file']) for r in csv.DictReader(open(os.path.join(ROOT, 'names.csv')))
         if r['file'].lower().endswith(('.cpp', '.c'))}
cbyname = collections.defaultdict(list)
for addr, n in cnames.items():
    cbyname[n.split('@')[0].lstrip('?')].append(addr)


def add(va, addr, why):
    if va in pair or addr in rpair or va not in d2r or addr not in cx:
        return False
    if why != 'name':
        if not os.environ.get('NO_NAME_SEED') and va in known and known[va] != cnames.get(addr, '').split('@')[0].lstrip('?'):
            return False      # D2R's name is known and says otherwise
        cf = stem(cx[addr]['file'])
        if why != 'string' and va in dfile and not cf.startswith('unknown') and dfile[va] != cf:
            return False      # D2R's asserts put it in another file: a call-graph guess, not trusted
        ratio = d2r[va]['size'] / max(cx[addr]['length'], 1)
        if not 0.6 <= ratio <= 4.0:
            return False      # x64 code is about 1.1-2.5x the x86 size; far outside that is a different function
    pair[va], rpair[addr], how[va] = addr, va, why
    return True


# names already known on the D2R side (curated, or from a verified match)
for va, n in (known.items() if not os.environ.get('NO_NAME_SEED') else []):
    if len(cbyname.get(n, [])) == 1:
        add(va, cbyname[n][0], 'name')

# assert lines: source line order survives even where function order does not. Per file, align the functions of
# both sides by their first assert line; D2R's line is 1.14d's plus a small drift that changes slowly down the file.
def align(dl, cl):
    """dl, cl: [(line, key)] sorted. Longest chain of pairs with drift d2r-1.14d in [-2, 80], step change <= 12."""
    best = {}
    for i, (a, va) in enumerate(dl):
        for j, (b, ad) in enumerate(cl):
            d = a - b
            if not -2 <= d <= 80:
                continue
            cand = [(1, None)]
            for (i2, j2), (n, prev, d2) in best.items():
                if i2 < i and j2 < j and abs(d - d2) <= 12:
                    cand.append((n + 1, (i2, j2)))
            n, prev = max(cand, key=lambda x: x[0])
            best[(i, j)] = (n, prev, d)
    if not best:
        return []
    k = max(best, key=lambda x: best[x][0])
    out = []
    while k:
        out.append((dl[k[0]][1], cl[k[1]][1]))
        k = best[k][1]
    return out


dby, cby = collections.defaultdict(list), collections.defaultdict(list)
for va, f in d2r.items():
    if f['asserts']:
        fs = collections.Counter(x[0] for x in f['asserts']).most_common(1)[0][0]
        dby[fs].append((min(l for x, l in f['asserts'] if x == fs), va))
for addr, f in cx.items():
    if f['alines']:
        cby[stem(f['file'])].append((min(f['alines']), addr))
for fs in set(dby) & set(cby):
    dl, cl = sorted(dby[fs]), sorted(cby[fs])
    chain = align(dl, cl)
    if len(chain) < 3:      # a lone pair is no evidence of drift
        continue
    dline, cline = {v: l for l, v in dl}, {a: l for l, a in cl}
    chain.sort(key=lambda x: dline[x[0]])
    drifts = [dline[v] - cline[a] for v, a in chain]
    for k, (va, addr) in enumerate(chain):
        near = sorted(drifts[max(0, k - 3):k] + drifts[k + 1:k + 4])
        expect = dline[va] - near[len(near) // 2]
        # keep it only if the neighbours' drift points at this function and at no other of the file
        hits = [a for l, a in cl if abs(l - expect) <= 6]
        if hits == [addr]:
            add(va, addr, 'assert line')

# strings used by exactly one function on each side
sd, sc = collections.defaultdict(set), collections.defaultdict(set)
for va, f in d2r.items():
    for s in f['strings']:
        sd[s].add(va)
for addr, f in cx.items():
    for s in f['strings']:
        sc[s].add(addr)
votes = collections.defaultdict(collections.Counter)
for s in set(sd) & set(sc):
    if len(sd[s]) == 1 and len(sc[s]) == 1:
        votes[next(iter(sd[s]))][next(iter(sc[s]))] += 1
for va, c in sorted(votes.items()):
    best = c.most_common(2)
    if len(best) == 1 or best[0][1] > best[1][1]:
        add(va, best[0][0], 'string')

# strings shared by a few functions on each side: the best set overlap, when it is clear
for va, f in d2r.items():
    if va in pair or len(f['strings']) < 2:
        continue
    rare = {x for x in f['strings'] if x in sc and len(sd[x]) <= 3 and len(sc[x]) <= 3}
    if len(rare) < 2:
        continue
    score = collections.Counter(c for x in rare for c in sc[x] if c not in rpair)
    best = score.most_common(2)
    if not best or best[0][1] < 2 or (len(best) > 1 and best[1][1] == best[0][1]):
        continue
    c = best[0][0]
    if best[0][1] / len(rare | {x for x in cx[c]['strings'] if x in sd}) >= 0.5:
        add(va, c, 'string set')

callers_c = collections.defaultdict(set)
for addr, f in cx.items():
    for t in set(f['calls']):
        callers_c[t].add(addr)
for rnd in range(20):
    grown = 0
    for va, addr in list(pair.items()):
        D, C = d2r[va]['calls'], cx[addr]['calls']
        if D and len(D) == len(C) and all(t is None or t not in pair or pair[t] == c for t, c in zip(D, C)):
            for t, c in zip(D, C):
                if t is not None and add(t, c, 'callee order'):
                    grown += 1
    for va, f in d2r.items():
        if va in pair:
            continue
        S = {pair[t] for t in f['calls'] if t in pair}
        if len(S) < 2:
            continue
        cand = collections.Counter(y for c in S for y in callers_c[c] if y not in rpair)
        if not cand:
            continue
        best = cand.most_common(2)
        y, k = best[0]
        known_y = {c for c in cx[y]['calls'] if c in rpair}
        if k >= 2 and k / len(S | known_y) >= 0.6 and (len(best) == 1 or best[1][1] < k) \
                and 0.5 <= len(f['calls']) / max(len(cx[y]['calls']), 1) <= 2.5:
            if add(va, y, 'shared callees'):
                grown += 1
    if not grown:
        break

out = [dict(va=va_key(va), codex='0x%08X' % addr, codex_name=cnames.get(addr, ''), codex_file=cx[addr]['file'],
            method=how[va], confidence='high' if how[va] in ('string', 'name', 'string set') else 'medium')
       for va, addr in sorted(pair.items())]
json.dump(dict(codex_commit=os.popen('git -C "%s" rev-parse --short HEAD' % CODEX).read().strip(), pairs=out),
          open(os.path.join(ROOT, 'build', 'codex_pairs.json'), 'w'), indent=1)
print('pairs: %d %s' % (len(out), dict(collections.Counter(p['method'] for p in out))))
