# nearscan.py LO HI MIN: open functions whose masked stream is close (>= MIN) to a verified function of the same size
import sys, os, struct, json, re, difflib, capstone, collections
sys.path.insert(0, '/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r')
from common import *; from workqueue import *
lo, hi, mn = int(sys.argv[1]), int(sys.argv[2]), float(sys.argv[3])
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
ver = collections.defaultdict(list)
for st in ('matched', 'submitted'):
    for v in os.listdir('queue/' + st):
        try: va = int(v, 16)
        except: continue
        n = F.get(va, 0)
        if lo <= n <= hi: ver[n].append(va)
rows = open_functions({'min_size': lo, 'max_size': hi}, '2r-l18v')
cache = {}
hits = []
for s, va, r, n in rows:
    v = int(va, 16)
    if v >= 0x141540000 or s not in ver: continue
    a = sig(v, s); best = (0, 0)
    for w in ver[s][:400]:
        if w not in cache: cache[w] = sig(w, s)
        sm = difflib.SequenceMatcher(None, a, cache[w], autojunk=False)
        if sm.real_quick_ratio() < mn or sm.quick_ratio() < mn: continue
        q = sm.ratio()
        if q > best[0]: best = (q, w)
    if best[0] >= mn: hits.append((best[0], s, va, '%X' % best[1]))
hits.sort(reverse=True)
open('/home/claude/exp/nearhits.txt', 'w').write('\n'.join('%s %s %.3f' % (h[2][-9:], h[3], h[0]) for h in hits) + '\n')
print(len(hits), hits[:20])
