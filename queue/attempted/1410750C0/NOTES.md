
## 2r-s48u (claude-cloud-l2), 2026-12-22 05:30:01Z

# 0x1410750C0 (scaled size, narrowed below half blend; returns a mirrored vector and the vector)

candidate.cpp gets the shape right: /GS cookie (comes from the vector's operator[] making the local
address-taken), the mirror built with a 3-float constructor (z through [rsp+8], x/y joined by unpcklps), and both
vectors copied as 8+4 bytes. It is still 16 bytes short: the image keeps the blend in xmm7 (saves xmm6 and xmm7,
frame 0x58) and puts the root in xmm3 with `movaps xmm3,xmm2; sqrtss xmm3,xmm2`, root*x into a fresh register.
Ours allocates one register lower everywhere and does `sqrtss xmm0,xmm2`.

Tried: _mm_set_ss / _mm_set1_ps / _mm_load_ss around _mm_sqrt_ss; `*=` and a whole-vector rebuild for the
narrowing; constructor or element-wise init of the size; load order of scale and blend; aggregate vs assignment
for the result. Register allocation, likely PGO/LTCG.
