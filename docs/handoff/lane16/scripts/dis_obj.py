# usage: dis_obj.py <obj> [symbol-substring]  -- disassemble .text sections of a COFF object
import sys, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_64
data = open(sys.argv[1], 'rb').read()
want = sys.argv[2] if len(sys.argv) > 2 else ''
mach, nsec, _, symoff, nsym, opt, _ = struct.unpack_from('<HHIIIHH', data, 0)
if mach == 0 and nsec == 0xFFFF:  # bigobj
    nsec, symoff, nsym = struct.unpack_from('<I', data, 44)[0], *struct.unpack_from('<II', data, 48)
    shdr = 56; symsz = 20
else:
    shdr = 20 + opt; symsz = 18
strtab = symoff + nsym * symsz
secs = []
for i in range(nsec):
    o = shdr + 40 * i
    name = data[o:o+8].rstrip(b'\0').decode(errors='replace')
    size, ptr, rel, _, nrel = struct.unpack_from('<IIIIH', data, o + 16)
    secs.append((name, size, ptr, rel, nrel))
def symname(i):
    o = symoff + i * symsz
    if data[o:o+4] == b'\0\0\0\0':
        so = strtab + struct.unpack_from('<I', data, o + 4)[0]
        return data[so:data.index(b'\0', so)].decode(errors='replace')
    return data[o:o+8].rstrip(b'\0').decode(errors='replace')
syms = {}
i = 0
while i < nsym:
    o = symoff + i * symsz
    val = struct.unpack_from('<I', data, o + 8)[0]
    sec = struct.unpack_from('<i' if symsz == 20 else '<h', data, o + 12)[0]
    naux = data[o + symsz - 1]
    if sec > 0: syms.setdefault(sec, []).append((val, symname(i)))
    i += 1 + naux
md = Cs(CS_ARCH_X86, CS_MODE_64)
for si, (name, size, ptr, rel, nrel) in enumerate(secs, 1):
    if not name.startswith('.text'): continue
    names = [n for v, n in syms.get(si, [])]
    if want and not any(want in n for n in names): continue
    relocs = {}
    for r in range(nrel):
        va, sidx, typ = struct.unpack_from('<IIH', data, rel + 10 * r)
        relocs[va] = symname(sidx)
    print('==', name, names[:3])
    for ins in md.disasm(data[ptr:ptr+size], 0):
        rs = [relocs[a] for a in range(ins.address, ins.address + ins.size) if a in relocs]
        print('%04X  %-40s %s' % (ins.address, ins.mnemonic + ' ' + ins.op_str, ('; ' + rs[0]) if rs else ''))
