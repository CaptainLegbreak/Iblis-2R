# usage: python3 -I dis_obj.py file.obj [symbol-substring]  -- disassembles COFF .text sections
import sys, struct, capstone
d = open(sys.argv[1], 'rb').read()
want = sys.argv[2] if len(sys.argv) > 2 else ''
mach, nsec, _, symoff, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0)
secs = []
for i in range(nsec):
    o = 20 + opt + 40 * i
    name = d[o:o+8].rstrip(b'\0'); size, ptr = struct.unpack_from('<II', d, o + 16)
    secs.append((name, size, ptr))
strtab = symoff + 18 * nsym
syms = []
i = 0
while i < nsym:
    o = symoff + 18 * i
    n = d[o:o+8]
    if n[:4] == b'\0\0\0\0':
        so = strtab + struct.unpack_from('<I', n, 4)[0]; nm = d[so:d.index(b'\0', so)].decode()
    else:
        nm = n.rstrip(b'\0').decode()
    val, sec, typ, cls, aux = struct.unpack_from('<IhHBB', d, o + 8)
    if sec > 0 and (typ & 0x20) and cls == 2:
        syms.append((nm, sec, val))
    i += 1 + aux
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
for nm, sec, val in syms:
    if want and want not in nm: continue
    name, size, ptr = secs[sec - 1]
    print('==', nm)
    for ins in md.disasm(d[ptr + val:ptr + size], val):
        print('  %04x  %-8s %s' % (ins.address, ins.mnemonic, ins.op_str))
