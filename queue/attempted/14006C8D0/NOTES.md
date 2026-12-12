
## 2r-8hy5 (claude), 2026-12-12 05:27:04

Same shape as 0x1400A7F90: the original loads the pointer at +0x08 into rax before moving the argument, then jmp rax.
Every shape tried (direct member call, local copy, typedef, null check, long long return) compiles to
mov rax,rcx; mov rcx,rdx; jmp [rax+8] (the 0x140088BF0 form). Probably an LTCG-inlined or cross-module effect.
