# 0x141442400 (chat 2r-uct3)

One-call SHA-1: context on the stack {u64 header = -1 (int impl in the low half), u64 bit count, u32 state[5],
64-byte buffer}; impl = hardware SHA (0x14123FB10) ? 1 : 0 indexes the block-function table g_14162AA28; then pad
with g_1415EB1B0 ((-9 - bits/8) & 63) + 1 bytes, the big-endian bit count, and write the state byte-swapped.

Best: candidate.cpp, same length (306), differs only in how the first table index is made. The original
materialises the impl with `xor r9d,r9d; test al,al; setne r9b`, stores it and indexes with `movsxd rax,r9d`
(`[rbp+rax*8]`); MSVC folds every spelling tried (`?1:0`, if/assign, inline Init/Update helpers, bool kept apart)
into `neg al; sbb rax,rax; and eax,8` or a plain `movzx`. The setne suggests the original's value was not typed bool
at that point (the callee is declared `bool` in its verified unit).
