
## 2r-uct3 (claude), 2026-12-13 00:33:04

# 0x1409DB7F0

Index lookup: reads a 16-bit slot index, returns null for 0xFFFF, indexes an extra table above 0x186, otherwise calls the builtin getter at vtable +0x28.

Blocked on branch layout. The original places `xor eax,eax; ret` inline right after the 0xFFFF test (jne over it); every form tried (early return, nested if, ternary, inline helpers, unsigned short index) makes MSVC 19.28 sink the return-0 block to the end or pick a different register. Tried 11 variants; best is the inline-helper form now in candidate.cpp (52 bytes differ from +0x1a, all layout).
