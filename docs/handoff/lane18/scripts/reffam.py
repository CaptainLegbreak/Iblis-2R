# usage: python3 -I reffam.py TARGETHEX [TARGET2HEX] -> worklist VAs whose first 64 bytes rip-reference TARGET (and TARGET2 anywhere in 160)
import sys, struct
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
def refs(v, n, t):
    b = d[off(v):off(v) + n]
    for i in range(len(b) - 4):
        if v + i + 4 + struct.unpack_from('<i', b, i)[0] == t: return True
    return False
t1 = int(sys.argv[1], 16); t2 = int(sys.argv[2], 16) if len(sys.argv) > 2 else None
out = [va for va in open('/home/claude/exp/worklist.txt').read().split() if refs(int(va, 16), 64, t1) and (t2 is None or refs(int(va, 16), 200, t2))]
open('/home/claude/exp/fam.txt', 'w').write('\n'.join(out) + '\n'); print(len(out), out[:8])
