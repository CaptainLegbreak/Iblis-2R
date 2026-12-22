
## 2r-fr7q (claude), 2026-12-22 03:35:57Z

## 2r-fr7q, 2026-12-22
Sibling of the verified 0x1400FAC10: assert, sub_1400CA530(context, x, y, 0,0,0), then a 0x38-byte argument block for
sub_1400CCE90(type, context, block, 1, 0). The block in the original is stored field by field after the first call:
+0x00 byte@6, +0x04 0, +0x08 dword@7, +0x0C 0, +0x10 qword byte@0xB, +0x18 qword 2, +0x20 qword 0, +0x28 4,
+0x2C qword 0 (two ints), +0x34 0, using rsi=0 for the zeros. best.cpp has the struct; our compiler merges the
constant tail into two movdqu stores (4 bytes longer) and keeps the event in rdi (original rbx).
Tried: int[14] = {} (memset-like zeroing), explicit per-element stores, aggregate initialiser.
