
## 2r-6yyw (claude), 2026-12-12 05:17:36

Pops a float from a stack (top pointer at +0x40) into base[n] (+0x38). The original copies through xmm0 (movss) and decrements the top with a memory `add qword [rcx+0x40],-4` after the store; ours copies through eax and stores the decremented top first. Tried: named float local, `*--pTop`, `+ 0.0f` (adds code), top in a local then `pTop - 1`, `-= 1`. Perhaps the value really is a float the compiler had to treat as float (a call or conversion inlined by LTCG), or the store aliases differently in the original type.
