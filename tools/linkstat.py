#!/usr/bin/env python3
"""Can the verified sources be linked? Compiles every one, places its function at its address and counts what a linker
would need.

  linkstat.py [--jobs N] [--limit N] [--json PATH]

For each unit in queue/matched the target function's bytes are compared with the image, relocated fields aside; where
they are equal, each relocation's target is read from the image, which says what address the symbol stands for. From that:

  placed      functions whose own compiled bytes can go to their address as they are, and those that need one of
              match.py's recorded tolerances (LTCG, PGO, home slots) or more than this quick compare can follow
  references  to verified functions, by whether the symbol has the name its definition has (a linker would join them) or
              only the same address (it would not); to functions nobody has solved; to data and strings
Nothing is written to the repo except with --json."""
import argparse, collections, json, os, shutil, struct, sys, tempfile
from multiprocessing import Pool
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *

IMG = []


def one(names):
    if not IMG:
        IMG.append(Image(settings()['image']))
        IMG.append({int(v, 16) if isinstance(v, str) else v: f['size'] for v, f in functions().items()})
    img, size = IMG
    out = []
    with tempfile.TemporaryDirectory() as d:
        src = {}
        for n in names:
            p = os.path.join(d, n + '.cpp')
            shutil.copy(os.path.join(ROOT, 'queue', 'matched', n, 'candidate.cpp'), p)
            src[p] = n
        objs = compile_units(list(src))
        for p, n in src.items():
            va = int(n, 16)
            r = dict(va=n, size=size.get(va, 0), state='nocompile', name=None, refs=[])
            out.append(r)
            if not objs.get(p):
                continue
            o = Obj(objs[p])
            defs, _ = markers(p)
            want = [k for k, v in defs.items() if int(va_key(v), 16) == va]
            if not want or want[0].startswith('thunk:'):
                r['state'] = 'thunk'
                continue
            fs = [s for s in o.functions() if undecorate_base(s['name']) == want[0]] or \
                [s for s in o.functions() if undecorate_base(s['name']).split('::')[-1] == want[0].split('::')[-1]]
            if not fs:
                r['state'] = 'noname'
                continue
            r['name'] = fs[0]['name']
            sec, a, b = o.extent(fs[0])
            code = bytearray(sec['data'][a:b])
            real = bytearray(img.read(va - BASE, len(code)))
            rel = [(off - a, idx, kind) for off, idx, kind in sec['relocs'] if a <= off < b]
            for off, idx, kind in rel:
                w = 8 if kind == 'ADDR64' else 4
                code[off:off + w] = real[off:off + w]
            n_ = min(r['size'] or len(code), len(code))
            r['state'] = 'placed' if bytes(code[:n_]) == bytes(real[:n_]) and set(code[n_:]) <= {0xCC, 0x90} else 'tolerance'
            if r['state'] != 'placed':
                continue
            for off, idx, kind in rel:
                if not kind.startswith('REL32'):
                    continue
                s = o.symbols[idx]
                t = va + off + 4 + struct.unpack_from('<i', real, off)[0]
                call = off and (real[off - 1] in (0xE8, 0xE9))
                add = struct.unpack_from('<i', sec['data'], a + off)[0]
                r['refs'].append((t, s['name'], bool(call), s['sec'] > 0, add))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--jobs', type=int, default=2)
    ap.add_argument('--limit', type=int)
    ap.add_argument('--json')
    a = ap.parse_args()
    L = sorted(os.listdir(os.path.join(ROOT, 'queue', 'matched')))
    L = [x for x in L if os.path.exists(os.path.join(ROOT, 'queue', 'matched', x, 'candidate.cpp'))]
    if a.limit:
        L = L[::max(1, len(L) // a.limit)]
    R = []
    with Pool(a.jobs) as p:
        for k, r in enumerate(p.imap_unordered(one, [L[i:i + 50] for i in range(0, len(L), 50)])):
            R += r
            if k % 60 == 59:
                print(len(R), file=sys.stderr, flush=True)
    st, by = collections.Counter(), collections.Counter()
    for r in R:
        st[r['state']] += 1
        by[r['state']] += r['size']
    name = {int(r['va'], 16): r['name'] for r in R if r['name']}
    have = {int(x, 16) for x in L}
    fn = {int(v, 16) if isinstance(v, str) else v: f['state'] for v, f in functions().items()}
    used = collections.defaultdict(collections.Counter)
    c, joined, bad = collections.Counter(), 0, collections.Counter()
    # a variable: do all units give it one decorated name (one definition would serve them), and is its start value known
    img = Image(settings()['image'])
    names = collections.defaultdict(collections.Counter)
    for r in R:
        for t, s, call, inside, add in r['refs']:
            if t not in fn and not inside:
                names[t - add][s] += 1
    raw = {n: (BASE + va, rs, vs) for n, va, vs, rp, rs in img.secs}

    def storage(t):
        for n, (at, rs, vs) in raw.items():
            if at <= t < at + max(rs, vs):
                return 'read-only' if n == '.rdata' else 'starts at zero' if n == '.data' and t >= at + rs else \
                    'start value not in the image' if n == '.data' else n
        return 'import or other'
    main_name = {t: k.most_common(1)[0][0] for t, k in names.items()}      # the one a definition would have
    data = collections.Counter()
    for t, k in names.items():
        data[storage(t), 'one name' if len(k) == 1 else 'several names'] += 1
    for r in R:
        ok = True
        for t, s, call, inside, add in r['refs']:
            if t in fn:
                if fn[t] in ('middleware', 'stub', 'protected', 'missing'):
                    k = 'function: ' + ('runtime or library' if fn[t] == 'middleware' else fn[t])
                elif t not in have:
                    k = 'function: not solved'
                elif t not in name:
                    k = 'function: verified, name not read'
                elif name[t] == s:
                    k = 'function: verified, same name'
                elif inside:
                    k = 'function: verified, a copy in the unit itself'
                else:
                    k = 'function: verified, other name'
                    bad[t] += 1
                    used[t][s] += 1
            else:
                k = 'data the unit makes itself (strings, constants)' if inside else \
                    'data, %s, %s' % ("the variable's name" if main_name[t - add] == s else 'another name', storage(t - add))
            c[k] += 1
            ok &= k in ('function: verified, same name', 'function: runtime or library',
                        'data the unit makes itself (strings, constants)', "data, the variable's name, starts at zero")
        joined += ok and r['state'] == 'placed'
    print('units', len(R), dict(st))
    print('bytes', dict(by))
    print('references', sum(c.values()))
    for k, n in c.most_common():
        print('  %8d  %s' % (n, k))
    print('variables')
    for (st_, nm), n in data.most_common():
        print('  %8d  %s, %s' % (n, st_, nm))
    print('units whose every reference would link by name, with each zero-initialised variable defined under its most used name:', joined)
    if a.json:
        json.dump(dict(symbols={va_key(t): dict(k) for t, k in sorted(names.items())}, state=st, bytes=by, refs=c, joined=joined, variables={'%s, %s' % k: n for k, n in data.items()}, worst=[('%X' % t, n, name[t], dict(used[t].most_common(6))) for t, n in bad.most_common(1500)]),
                  open(a.json, 'w'), indent=1)


if __name__ == '__main__':
    main()
