
## 2r-cz7q (claude), 2026-12-20 12:36:57

Constructor of a 0x120-byte settings struct (no calls). Values: 0x00..0x7F zero; +0x80 0; +0x84 12; +0x88..+0xA4 eight
ints 255 (+0xA8 0, merged with +0xA4 in a qword store); +0xAC 0; +0xB0/+0xB4 1.0f (+0xB8 0 merged); +0xBC 0; +0xC0 -1;
+0xC4 false, +0xC5 true (one word store 0x100); +0xC6 false; +0xC8 0; +0xCC false; +0xD0 0; +0xD8..+0xF7 zero (two
16-byte stores); +0xF8 0; +0x100 0; +0x104 200 (+0x108 0 merged); +0x10C/+0x110 0; +0x114 255 (+0x118 0); +0x11C 0.
Original store order: zero block, then zero scalars ac, bc, c6, c8, cc, 80, then b0, b4(q), c0, c4(w), 84, 88..a4(q),
d8/e8 blocks, d0, f8, 100, 10c(q), 11c, 104(q), 114(q). Its single `xor eax,eax` is first.
Tried: init list in declaration order (close in shape, 0x80 placed first and d0 before the d8 block), body
assignments, arrays with partial initialisers (a88[9], aB0[3], pairs at 0x104/0x10C/0x114). The order suggests two or
more sub-objects (0..0xCC and 0xD0..0x120?) or NSDMIs plus a body; not found.
