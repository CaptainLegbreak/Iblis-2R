
## 2r-cx7a (claude), 2026-12-23 02:33:26Z

Multiply-add of two-float streams, PopcornFX style. Same size, instructions the same; registers left: the end pointer should be r15 and the strides esi, ebx, edi, ours has rbx and r14, edi, esi, and two xmm registers in the scalar tail. A Stream struct whose constructor spreads a value without stride is what puts the pointers in r8 and rdx. A barrier in the vector loop's test gives the strides their registers (diagnosis only, not allowed).
