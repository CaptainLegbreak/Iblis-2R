
## 2r-l9k4 (claude), 2026-12-14 00:16:18

Init: sub_14061D0E0(this+0x70, 0); index from g_141F64F2C stored at +0x7C; +0x78 = 0; 12-byte table entry copied to
+0x80 (movsd + dword); 48 zero bytes at +0x8C..+0xBB; 1.0f at +0xBC.

Closest (best.cpp, 9 bytes differ): three 16-byte members zeroed with memset in source order A(+0x8C), C(+0xAC),
fScale, B(+0x9C). The original zeroes xmm1 early (before the movsd) and uses it for +0x9C (stored last), and a later
xmm0 for +0x8C and +0xAC; it also stores +0x8C before the +0x88 dword. Ours gets the two zero registers swapped and the
+0x88 store first. Tried: one 48-byte memset, per-float 0.0f stores, 4 vec3 + scale layouts, a 52-byte block struct
(value-init temporary, brace init), field-by-field entry copy. The split suggests two different kinds of member
(maybe a constructor-made sub-object) at +0x9C.
