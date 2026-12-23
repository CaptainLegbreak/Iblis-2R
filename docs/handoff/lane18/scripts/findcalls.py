# usage: python3 -I findcalls.py CHAT LO HI CALLEE1[,CALLEE2...] -> open VAs that call every listed callee (rel32 calls)
import sys, os, struct
sys.path.insert(0, '/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r')
from common import *
from workqueue import *
chat, lo, hi = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
want = [int(x, 16) for x in sys.argv[4].split(',')]
d = open('/home/claude/image/d2r95032.pe', 'rb').read()
pe = struct.unpack_from('<I', d, 0x3c)[0]; nsec = struct.unpack_from('<H', d, pe + 6)[0]; opt = struct.unpack_from('<H', d, pe + 20)[0]
secs = []
for i in range(nsec):
    o = pe + 24 + opt + 40 * i
    vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8); secs.append((va, vs, rp))
def off(v):
    r = v - 0x140000000
    for va, vs, rp in secs:
        if va <= r < va + vs: return rp + r - va
rows = open_functions({'min_size': lo, 'max_size': hi}, chat)
out = []
for s, va, r, n in rows:
    v = int(va, 16); o = off(v); b = d[o:o + s]
    tg = set()
    for i in range(len(b) - 4):
        if b[i] == 0xE8: tg.add(v + i + 5 + struct.unpack_from('<i', b, i + 1)[0])
    if all(w in tg for w in want): out.append((s, va))
out.sort()
open('/home/claude/exp/fam.txt', 'w').write('\n'.join(va for s, va in out) + '\n')
print(len(out), out[:12])
