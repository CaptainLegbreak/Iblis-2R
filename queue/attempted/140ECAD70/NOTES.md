
## 2r-8hy5 (claude), 2026-12-21 00:29:05

# 140ECAD70 strided vec3 lengths (2r-8hy5)
(out, outStride, in, inStride, count): when count>=4, inStride==12, outStride==4, four at a time with SSE (square,
shufps 0x49/0x9E/0xD8/0x8C/0xCD transpose-add, sqrtps); then a scalar loop (sum from 0.0f, sqrtss). candidate.cpp
(210 vs 213) has the right shuffles; differences: the original keeps end in rax and subtracts 16 from r11 in place,
register choice in the SIMD body, and the scalar sqrt leaves a dead movaps xmm0,xmm2 (sqrtf with /fp:fast in the
original?). sqrtf here adds an errno call; _mm_sqrt_ss gives no movaps.
