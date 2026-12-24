#!/usr/bin/env python3
"""Find the solved function nearest to each open one, and show where the two differ.

contrib/lookalike.py with two changes: `list` takes every open function, the untouched ones too, and LOOSE=1 blanks all numbers
(offsets and sizes), which finds twins whose structs differ.

  python3 contrib/lane32/look.py list [out.json]     every open function with its three nearest solved ones, best first
  python3 contrib/lane32/look.py pair <VA> <solved VA> [-s]   both listings side by side, equal runs folded; -s adds the solved source

`list` compares runs of four neighbouring instructions, with branch targets and rip-relative addresses blanked, so it also finds
functions of another length than the solved one (tools/clone_port.py needs the same instruction sequence). Library code is left out.
Above a share of about 0.6 the solved source usually ports by hand: change the names, offsets and callees that `pair` marks, keep the
shape. From 0.45 to 0.6 it is still the best place to see how the element type or container was written. Reads the game image from your
own copy; both print to the terminal only: keep listings out of the repo.
"""
import collections, difflib, json, os, re, sys
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, R + '/tools')
os.chdir(R)
import common
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

BASE = 0x140000000; LOOSE = os.environ.get('LOOSE')
short = lambda k: '%X' % int(k, 16)


def image():
    st = common.settings()
    return common.Image(st['image']) if 'image' in st else common.Image()


def not_targets():
    n = {short(k) for k, x in common.functions().items() if x.get('state') in ('middleware', 'protected', 'missing')}
    n |= {short(v) for v in re.findall(r'"(0x0*14[0-9A-Fa-f]{7})"', open('build/library_functions.json').read())}
    return n


def nearest(out):
    img, md = image(), Cs(CS_ARCH_X86, CS_MODE_64)
    names = lambda d: {x.split('.')[0] for x in os.listdir('queue/' + d)} if os.path.isdir('queue/' + d) else set()
    solved = names('matched') | names('submitted')
    unsolved = {'%X' % int(k,16) for k in common.functions()} - solved - names('claimed') - not_targets()
    rip, num = re.compile(r'rip [+-] 0x[0-9a-f]+'), re.compile(r'^0x[0-9a-f]+$')

    def lines(va, size):
        q = []
        for _, _, m, o in md.disasm_lite(img.read(va - BASE, size), 0):
            if 'rip' in o:
                o = rip.sub('G', o)
            elif m[0] == 'j' or m == 'call':
                o = num.sub('T', o)
            q.append(m + (re.sub(r'0x[0-9a-f]+','N',o) if LOOSE else o))
        return q

    idx, todo, length = collections.defaultdict(list), {}, {}
    for f in json.load(open('build/functions.json'))['functions']:
        va, size = int(f[0], 16), f[1]
        s = '%X' % va
        if not 30 <= size <= 6000 or s not in solved and s not in unsolved:
            continue
        q = lines(va, size)
        k = {tuple(q[i:i + 4]) for i in range(len(q) - 3)}
        if s in solved:
            length[s] = len(q)
            for h in k:
                idx[h].append(s)
        else:
            todo[s] = (len(q), k)
    rows = []
    for s, (n, k) in todo.items():
        c = collections.Counter()
        for h in k:
            hit = idx.get(h, ())
            if len(hit) < 400:                  # a run that is everywhere says nothing
                c.update(hit)
        best = c.most_common(3)
        if best:
            rows.append((round(best[0][1] / len(k), 3), s, n, [(t, length[t]) for t, _ in best]))
    rows.sort(reverse=True)
    if out:
        json.dump(rows, open(out, 'w'))
    for share, s, n, best in rows if not out else rows[:40]:
        print(share, s, n, ' '.join('%s(%d)' % b for b in best))


def pair(v, s, source):
    img, size = image(), {int(x[0], 16): x[1] for x in json.load(open('build/functions.json'))['functions']}

    def dis(va):
        r = []
        for i in Cs(CS_ARCH_X86, CS_MODE_64).disasm(img.read(va - BASE, size[va]), va):
            o = i.op_str
            m = re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]', o)
            if m:
                o = o.replace(m[0], '[%X]' % (i.address + i.size + int(m[1] + m[2], 16)))
            key = o
            if i.mnemonic[0] == 'j' and o.startswith('0x'):
                t = int(o, 16)
                o, key = '%03x' % (t - va) if va <= t < va + size[va] else o, 'T'
            r.append((i.mnemonic + ' ' + key, '%03x %s %s' % (i.address - va, i.mnemonic, o)))
        return r

    a, b = dis(int(v, 16)), dis(int(s, 16))
    print('=====', v, size[int(v, 16)], 'against solved', s, size[int(s, 16)])
    for tag, x1, x2, y1, y2 in difflib.SequenceMatcher(None, [x[0] for x in a], [x[0] for x in b], False).get_opcodes():
        if tag == 'equal':
            for x in a[x1:x2] if x2 - x1 < 4 else [a[x1], ('', '   ...'), a[x2 - 1]]:
                print('   ', x[1])
            continue
        for k in range(max(x2 - x1, y2 - y1)):
            print('* %-62s| %s' % (a[x1 + k][1] if x1 + k < x2 else '', b[y1 + k][1] if y1 + k < y2 else ''))
    for q in ('matched', 'submitted') if source else ():
        p = 'queue/%s/%s/candidate.cpp' % (q, short(s))
        if os.path.exists(p):
            print(open(p).read())
            break


if __name__ == '__main__':
    a = [x for x in sys.argv[1:] if x != '-s']
    if a[:1] == ['list']:
        nearest(a[1] if len(a) > 1 else None)
    elif a[:1] == ['pair'] and len(a) == 3:
        pair(a[1], a[2], '-s' in sys.argv)
    else:
        sys.exit(__doc__)
