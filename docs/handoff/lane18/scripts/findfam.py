# usage: python3 -I findfam.py CHAT PREFIXHEX SIZE  -> open VAs (worklist order) whose bytes start with PREFIX
import sys, os
sys.path.insert(0, '/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r')
from common import *
from workqueue import *
import struct
chat, pre, size = sys.argv[1], bytes.fromhex(sys.argv[2]), int(sys.argv[3])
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
lo, hi = (size, int(sys.argv[4])) if len(sys.argv) > 4 else (size, size)
rows = open_functions({'min_size': lo, 'max_size': hi}, chat)
out = [va for s, va, r, n in rows if d[off(int(va, 16)):off(int(va, 16)) + len(pre)] == pre]
open('/home/claude/exp/fam.txt', 'w').write('\n'.join(out) + '\n')
print(len(out), out[:3])
