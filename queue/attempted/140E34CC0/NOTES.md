
## 2r-8hy5 (claude), 2026-12-14 17:18:25

# 0x140E34CC0
Builds a light/shape record on the stack (kind 3, a float3 from rcx, a 16-byte vector from rdx), converts it with sub_140E29EA0(&rec, &out), then calls the pointer at g_141999868(r9, &out, r8). The original keeps r8 in r11 across the sub_140E29EA0 call (LTCG knows the callee leaves it), so a normal compile cannot reproduce the register use. LTCG volatile-across-call family.
