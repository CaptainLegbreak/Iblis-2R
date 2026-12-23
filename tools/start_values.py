#!/usr/bin/env python3
"""Start values of this build's variables, read from the previous build: build/start_values.json.

  start_values.py IMAGE93847

This build's image has no start values (its .data is zero-filled up to a point), and Iblis-Resurrected's image of build 93847 has
them. A variable is paired through the functions build/d2r93847.json pairs: both are disassembled, instructions that are equal but
for an address are lined up, and each pair of addresses gets a vote weighted by the length of the run it stands in. Only numbers
and flags are written, never tables or strings, and only where the pairing is one to one.
Checked on the variables that start at zero in both builds: 717 of 732 agree (2026-12-22). The rest are wrong pairs or changed
values, so a value here is good evidence, not proof."""
import collections, difflib, json, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import datadefs
import capstone

OUT = os.path.join(ROOT, 'build', 'start_values.json')
FORMAT = {'int': '<i', 'unsigned int': '<I', 'float': '<f', 'double': '<d', 'bool': '<?', 'char': '<b', 'unsigned char': '<B', 'short': '<h',
          'unsigned short': '<H', 'long long': '<q', 'unsigned long long': '<Q', 'unsigned __int64': '<Q', '__int64': '<q', 'long': '<i',
          'unsigned long': '<I', 'volatile long': '<i', 'volatile long long': '<q'}
cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)


def code(im, va, n):
    """[(instruction with its address masked, the address)]"""
    out = []
    for i in cs.disasm(im.read(va - BASE, n), va):
        m = re.search(r'\[rip ([+-]) (0x[0-9a-f]+|\d+)\]', i.op_str)
        o, t = i.op_str, None
        if m:
            t = i.address + i.size + (int(m.group(2), 0) if m.group(1) == '+' else -int(m.group(2), 0))
            o = o.replace(m.group(0), '@')
        elif (i.mnemonic[0] == 'j' or i.mnemonic == 'call') and o.startswith('0x'):
            o = ''
        out.append((i.mnemonic + ' ' + o, t))
    return out


def text(t, raw):
    f = FORMAT[t.replace('const ', '')]
    v = struct.unpack(f, raw[:struct.calcsize(f)])[0]
    if f == '<?':
        return 'true' if v else 'false'
    if f == '<f':
        s = next(s for s in ('%.*g' % (k, v) for k in range(1, 10)) if struct.pack('<f', float(s)) == raw[:4])
        return (s if '.' in s or 'e' in s else s + '.0') + 'f'
    if f == '<d':
        return repr(v)
    return hex(v) if abs(v) > 0xFFFF else str(v)


def main():
    new, old = Image(settings()['image']), Image(sys.argv[1])
    pairs = json.load(open(os.path.join(ROOT, 'build', 'd2r93847.json')))
    size = {int(v, 16): f['size'] for v, f in functions().items()}
    votes = collections.defaultdict(collections.Counter)
    for b, a in pairs['addresses'].items():
        votes[int(a, 16)][int(b, 16)] += 50
    for p in pairs['pairs']:
        a, b = int(p['va'], 16), int(p['va93847'], 16)
        n = size.get(a)
        if not n:
            continue
        x, y = code(new, a, n), code(old, b, n + n // 2 + 64)
        stop = next((k for k, i in enumerate(y) if i[0].startswith('int3')), len(y))
        y = y[:stop]
        if len(x) > 4000 or len(y) > 4000:
            continue
        for i, q, run in difflib.SequenceMatcher(None, [k[0] for k in x], [k[0] for k in y], autojunk=False).get_matching_blocks():
            for k in range(run if run >= 4 else 0):
                if x[i + k][1] and y[q + k][1]:
                    votes[x[i + k][1]][y[q + k][1]] += run
    lo, zero, _ = datadefs.zero_from()
    (at, rs, vs), = [(BASE + va, rs, vs) for n, va, vs, rp, rs in old.secs if n == '.data']
    best = {}
    for a, c in votes.items():
        b, n = c.most_common(1)[0]
        if lo <= a < zero and n >= 0.7 * sum(c.values()) and at <= b < at + rs - 8 and n > best.get(b, (0, 0))[0]:
            best[b] = (n, a)
    decl, out = datadefs.collect(), {}
    for b, (n, a) in best.items():
        e = decl.get(va_key(a))
        t = e and e['types'].most_common(1)[0][0]
        if t and t.replace('const ', '') in FORMAT:
            out[va_key(a)] = dict(value=text(t, old.read(b - BASE, 8)), type=t, va93847=va_key(b))
    json.dump(dict(note='Start values of variables, from their pairs in build 93847 (tools/start_values.py).', values=dict(sorted(out.items()))),
              open(OUT, 'w'), indent=1)
    print('%d start values' % len(out))


if __name__ == '__main__':
    main()
