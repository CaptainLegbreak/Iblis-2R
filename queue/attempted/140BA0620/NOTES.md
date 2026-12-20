
## 2r-5d28 (claude), 2026-12-20 00:56:51

# 140BA0620 path split

best.cpp has the right logic and calls, but the registers differ from the third call on.

- The function clears a 0x30-byte output and finds the last backslash, then the last forward slash, with 0x1415898F0. It copies the file name with the strdup slot 0x141997938 and stores its length. It allocates the directory with the malloc slot 0x141998558 and copies it with 0x1415899BC; the source is the empty .rdata string when there is no slash. It copies the second argument, sets +0x2C to 1, and returns 0 (0x1B on any failure).
- Both wrappers are declared with typed arguments and differs notes, because their verified definitions are void.
- The original keeps the slash pointer in r12, rcx and r14, and builds the file-name pointer in rax (inc, or the path) before moving it into rcx. Ours builds it straight in rcx and keeps the slash pointer in rdi, so every register after that point is shifted.
- Tried: plain ternaries, if/else assignment, reordering the name and length lines, a named length expression, an inline slash finder (best, 73 lines differ) and the dir-source reassignment. Sizes ranged from 299 to 318.
