# open functions whose instruction stream equals a verified one's once addresses are masked
import sys, os, struct, json, re, collections, capstone
sys.path.insert(0, '/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r')
from common import *; from workqueue import *
lo, hi = int(sys.argv[1]), int(sys.argv[2])
d = open('/home/claude/image/d2r95032.pe', 'rb').read()
pe = struct.unpack_from('<I', d, 0x3c)[0]; ns = struct.unpack_from('<H', d, pe + 6)[0]; o = struct.unpack_from('<H', d, pe + 20)[0]
secs = [struct.unpack_from('<IIII', d, pe + 24 + o + 40 * i + 8) for i in range(ns)]
def off(v):
    r = v - 0x140000000
    for vs, va, rs, rp in secs:
        if va <= r < va + vs: return rp + r - va
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
rx = re.compile(r'0x[0-9a-f]{5,}')
def sig(va, n):
    b = d[off(va):off(va) + n]; out = []
    for x in md.disasm(b, va):
        s = x.op_str
        if x.mnemonic.startswith('j') or x.mnemonic == 'call': s = 'T'
        elif 'rip' in s: s = re.sub(r'rip [-+] 0x[0-9a-f]+', 'rip+D', s)
        else: s = rx.sub('K', s)
        s = re.sub(r"0x[0-9a-f]+", "N", s); s = re.sub(r"\b(r[0-9]+[dwb]?|[re]?[abcd]x|[abcd]l|[re]?[sd]il?|[re]?[sb]pl?|xmm[0-9]+)\b", "R", s); out.append(x.mnemonic + " " + s)
    return hash(tuple(out))
F = {int(a, 16): n for a, n, *_ in json.load(open('build/functions.json'))['functions']}
ver = {}
for st in ('matched', 'submitted'):
    for v in os.listdir('queue/' + st):
        try: va = int(v, 16)
        except: continue
        n = F.get(va, 0)
        if lo <= n <= hi: ver.setdefault((n, sig(va, n)), va)
rows = open_functions({'min_size': lo, 'max_size': hi}, '2r-l18v')
hits = []
for s, va, r, n in rows:
    v = int(va, 16)
    if v >= 0x141540000: continue
    k = (s, sig(v, s))
    if k in ver: hits.append((s, va, hex(ver[k])))
hits.sort()
open('/home/claude/exp/famhits3.txt', 'w').write('\n'.join('%s %s %d' % (a, b, c) for c, a, b in hits) + '\n')
print(len(hits), hits[:30])
