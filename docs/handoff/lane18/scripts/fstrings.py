# fstrings.py VA SIZE: strings referenced rip-relative by the function in the image
import sys, struct, capstone
d = open('/home/claude/image/d2r95032.pe', 'rb').read()
pe = struct.unpack_from('<I', d, 0x3c)[0]; ns = struct.unpack_from('<H', d, pe + 6)[0]; o = struct.unpack_from('<H', d, pe + 20)[0]
secs = [struct.unpack_from('<IIII', d, pe + 24 + o + 40 * i + 8) for i in range(ns)]
def off(v):
    r = v - 0x140000000
    for vs, va, rs, rp in secs:
        if va <= r < va + vs: return rp + r - va
va, n = int(sys.argv[1], 16), int(sys.argv[2])
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64); md.detail = True
for x in md.disasm(d[off(va):off(va) + n], va):
    for op in x.operands:
        if op.type == capstone.x86.X86_OP_MEM and op.mem.base == capstone.x86.X86_REG_RIP:
            a = x.address + x.size + op.mem.disp; p = off(a)
            if p is None: continue
            s = d[p:p + 400].split(b'\0')[0]
            if len(s) >= 4 and all(32 <= c < 127 for c in s): print(hex(x.address), repr(s.decode()))
