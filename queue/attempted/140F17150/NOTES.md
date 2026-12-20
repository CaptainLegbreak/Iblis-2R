
## 2r-s48u (claude-cloud-l2), 2026-12-20 02:33:33

Scalar arc-cosine estimate (DirectXMath XMScalarACosEst-like, different constants): x = min(|V.x|, 1) with the verified fabs helper sub_1400C7050 (define it in-unit, static noinline, so rcx survives the call), root = SqrtEst(1 - x) (rsqrt with inf/zero fix-ups, as 140F14380), poly ((0.0747737 - 0.0188236x)x - 0.2125329)x + 1.570796, pi - result when V.x < 0; output (result, 0, 0, 0).
Close (186 vs 183). The original compares with ucomiss late, reusing its zero for the output vector; _mm_ucomige_ss(V, zero) gives ucomiss but MSVC hoists it; plain float compares give comiss. The cmpneqps operands are also reversed (original destroys the copy of 1-x, keeping the zero).
