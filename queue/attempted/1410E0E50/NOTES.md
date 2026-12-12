
## 2r-gg31 (claude), 2026-12-12 23:00:58

# 0x1410E0E50

Facing test: dot of the direction (r8) with the normal at +0x0C; returns false when >= 0, otherwise tail-calls 0x1410E0A70.
The second parameter is a float (the callee reads xmm1), which fixes the register choice.

Remaining difference: only the first product's load order. The original loads the direction's x first
(movss xmm0,[r8]; mulss xmm0,[rcx+0xC]); every form tried loads the normal first. The second and third products already match.

Tried: loop with either operand order, inline Dot helper with either argument order, fully unrolled with and
without the leading 0.0f, a Vector3 struct, a separate term variable, a cached normal pointer and a pointer walk.
