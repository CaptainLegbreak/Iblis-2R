# For each callee: number of rel32 call (E8) and rel32 jmp (E9) sites in .text, plus short jmps (EB) into it.
import struct, sys
f = open('/home/claude/image_filled/d2r95032.pe', 'rb').read()
pe = struct.unpack_from('<I', f, 0x3c)[0]; ns = struct.unpack_from('<H', f, pe + 6)[0]; osz = struct.unpack_from('<H', f, pe + 20)[0]
for k in range(ns):
    o = pe + 24 + osz + 40 * k; vs, va, rs, ro = struct.unpack_from('<IIII', f, o + 8)
    if f[o:o + 8].rstrip(b'\0') == b'.text': tva, d = va, f[ro:ro + rs]
for a in sys.argv[1:]:
    rva = int(a, 16) - 0x140000000; e8 = []; e9 = []
    for i in range(len(d) - 5):
        b = d[i]
        if b in (0xe8, 0xe9) and tva + i + 5 + struct.unpack_from('<i', d, i + 1)[0] == rva:
            (e8 if b == 0xe8 else e9).append(hex(0x140000000 + tva + i))
    print(a, 'calls', len(e8), 'jmps', len(e9), e9[:4])
