# Disassembles one function from a candidate object, to read our code beside the brief:
#   python3 contrib/objdis.py work/<VA>/candidate.obj <symbol substring>
# usage: objdis.py <obj> <symbol-substring>  -- disassemble a COMDAT function from a COFF obj
import sys, struct, capstone
data = open(sys.argv[1], 'rb').read()
want = sys.argv[2]
nsec, = struct.unpack_from('<H', data, 2); symoff, nsym = struct.unpack_from('<II', data, 8)
secs = [struct.unpack_from('<8sIIIIIIHHI', data, 20 + i*40) for i in range(nsec)]
strtab = symoff + nsym*18
i = 0
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
while i < nsym:
    e = data[symoff+i*18: symoff+i*18+18]
    name = e[:8]
    if name[:4] == b'\0\0\0\0':
        o, = struct.unpack_from('<I', name, 4); n = data[strtab+o: data.index(b'\0', strtab+o)].decode()
    else:
        n = name.rstrip(b'\0').decode()
    val, sec, typ, cls, aux = struct.unpack_from('<IhHBB', e, 8)
    if want in n and typ == 0x20 and sec > 0:
        s = secs[sec-1]; raw = data[s[4]: s[4]+s[3]]
        print('==', n)
        for ins in md.disasm(raw[val:], 0):
            print('%04x  %-40s' % (ins.address, ins.mnemonic + ' ' + ins.op_str))
    i += 1 + aux
