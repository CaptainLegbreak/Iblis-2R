# usage: python3 -I worklist2.py CHAT LO HI -> /home/claude/exp/worklist.txt, skipping third-party ranges/skip list and
# the alloc-and-construct family (functions that open by loading the default-allocator global 0x141F2E780)
import sys, os, struct
sys.path.insert(0, '/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r')
from common import *
from workqueue import *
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
skip = set(l.split()[0].lower() for l in open('tools/skip_list.txt') if l.startswith('0x'))
chat = sys.argv[1]; lo, hi = int(sys.argv[2]), int(sys.argv[3])
rows = open_functions({'min_size': lo, 'max_size': hi}, chat)
out = []; fam = 0
for size, va, r, att in rows:
    v = int(va, 16)
    if 0x141540000 <= v < 0x1416B0000 or va.lower() in skip: continue
    b = d[off(v):off(v) + 64]
    i = b.find(b'\x48\x8b\x0d')
    if 0 <= i < 12 and v + i + 7 + struct.unpack_from('<i', b, i + 3)[0] == 0x141F2E780 and b'\xff\x50\x08' in b:
        fam += 1; continue
    out.append(va)
open('/home/claude/exp/worklist.txt', 'w').write('\n'.join(out) + '\n')
print(len(out), 'in worklist,', fam, 'alloc-family skipped; first:', out[:5])
