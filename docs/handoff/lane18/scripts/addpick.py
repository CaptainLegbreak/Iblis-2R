# addpick.py: for each open AddDesc (exp/adddesc_open.txt), the 3 verified AddDesc whose masked streams are closest
import sys, os, struct, json, re, difflib, capstone
sys.path.insert(0, '/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r')
d = open('/home/claude/image/d2r95032.pe', 'rb').read()
pe = struct.unpack_from('<I', d, 0x3c)[0]; ns = struct.unpack_from('<H', d, pe + 6)[0]; o = struct.unpack_from('<H', d, pe + 20)[0]
secs = [struct.unpack_from('<IIII', d, pe + 24 + o + 40 * i + 8) for i in range(ns)]
def off(v):
    r = v - 0x140000000
    for vs, va, rs, rp in secs:
        if va <= r < va + vs: return rp + r - va
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
def sig(va, n):
    b = d[off(va):off(va) + n]; out = []
    for x in md.disasm(b, va):
        s = x.op_str
        if x.mnemonic.startswith('j') or x.mnemonic == 'call': s = 'T'
        elif 'rip' in s: s = 'RIP'
        out.append(x.mnemonic + ' ' + s)
    return out
F = {int(a, 16): n for a, n, *_ in json.load(open('build/functions.json'))['functions']}
ver = []
for st in ('matched', 'submitted'):
    for v in os.listdir('queue/' + st):
        p = f'queue/{st}/{v}/candidate.cpp'
        if os.path.exists(p) and 'protobuf_AddDesc_' + v.upper().lstrip('0') in open(p, errors='replace').read():
            va = int(v, 16); ver.append((va, sig(va, F.get(va, 0))))
print('verified AddDesc', len(ver), file=sys.stderr)
for line in open('/home/claude/exp/adddesc_open.txt'):
    v = int(line.strip(), 16); s = sig(v, F[v])
    sc = sorted(((difflib.SequenceMatcher(None, s, t, autojunk=False).ratio(), w) for w, t in ver if abs(len(t) - len(s)) < 40), reverse=True)[:3]
    print('%X' % v, F[v], ' '.join('%X:%.3f' % (w, r) for r, w in sc))
