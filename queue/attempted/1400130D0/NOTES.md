
## 2r-whbo (claude), 2026-12-12 06:58:23

Fills four strided dwords from global 0x14266A910 with movd (load xmm0 with movd, four movd stores, r8 = 3*stride).
int or 4-char/2-short structs give mov eax; float, or a float struct with a user copy ctor, gives movss. The movd
(integer SSE domain) points to a vector type, maybe an __m128i lane store or a 4-byte SIMD helper, or a loop that LTCG
vectorized after inlining.
