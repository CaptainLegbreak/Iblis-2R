# For each callee VA: every rel32 call/jmp, rip-relative lea/mov, and absolute 8-byte pointer to it in the image.
import struct, re, sys
f = open('/home/claude/image_filled/d2r95032.pe', 'rb').read()
pe = struct.unpack_from('<I', f, 0x3c)[0]; ns = struct.unpack_from('<H', f, pe + 6)[0]; osz = struct.unpack_from('<H', f, pe + 20)[0]
secs = []
for k in range(ns):
    o = pe + 24 + osz + 40 * k; vs, va, rs, ro = struct.unpack_from('<IIII', f, o + 8); secs.append((f[o:o + 8].rstrip(b'\0'), va, rs, ro))
text = [s for s in secs if s[0] == b'.text'][0]
d = f[text[3]:text[3] + text[2]]; tva = text[1]
for a in sys.argv[1:]:
    T = int(a, 16); rva = T - 0x140000000; out = {'rel': 0, 'lea/riprel': [], 'abs': []}
    for m in re.finditer(re.escape(struct.pack('<Q', T)), f):
        out['abs'].append(m.start())
    for i in range(len(d) - 7):
        b = d[i]
        if b in (0xe8, 0xe9) and tva + i + 5 + struct.unpack_from('<i', d, i + 1)[0] == rva: out['rel'] += 1
        elif b in (0x48, 0x4c) and d[i + 1] in (0x8d, 0x8b) and (d[i + 2] & 0xC7) == 5 and tva + i + 7 + struct.unpack_from('<i', d, i + 3)[0] == rva:
            out['lea/riprel'].append(hex(0x140000000 + tva + i))
    print(a, out)
