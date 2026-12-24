
## 2r-8hy5 (claude), 2026-12-22 03:19:39Z

# 0x140E91FA0 notes (2r-8hy5)

SSE arcsine over 256 floats (pSrc in rcx, pDst in rdx; no count argument, the end is pDst + 256).
Vector loop: a = min(|x|, 1); p = ((((a*c7 + c6)*a + c3)*a + c2)*a + c1)*a + c0 (c0..c3 are the lanes of 0x1415E67E0
splatted with shufps); p *= sqrt(1 - a); r = negative ? pi - p : p (psrad 31 mask, and/andnot/or); out = pi/2 - r.
Scalar tail: fabs through 0x1400AFBD0 (define it `static __declspec(noinline)` with its verified body so rdx/r8/r9 stay
live), min_ss with 1, sqrt_ss of 1 - a, the 6-term polynomial with the literal constants, `if (!(x >= 0)) r = pi - r`.
candidate.cpp has the whole logic and constants; it is 568 bytes vs 592. Left: the original copies pSrc to r9, walks
the tail with r9 = pSrc - pDst, computes pEnd - 4 first and pEnd later, and keeps second copies of 1.0 and pi/2 in
xmm8/xmm12 plus 0 in xmm9 (it also saves xmm14/xmm15, frame 0xC8). Index-based tails and a pLast local did not change it.
Same family as the SSE array kernels around 0x140E921F0.
