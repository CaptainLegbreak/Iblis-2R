
## 2r-8hpw (claude), 2026-12-19 23:25:03

# 0x140E91C40: sincos of a splatted float (Cephes / sse_mathfun-style sincos_ps)

f(const float4* pAngle, float4* pSin, float4* pCos). Named constant vectors: 0x1415E6840 {4/pi, -DP1, -DP2, -DP3},
0x1415E6850 {sin p0, p1, p2, -0.5}, 0x1415E6860 {cos p0, p1, p2, 2^23 (range limit)}, 0x1415E6BF0 abs mask,
0x1415E6C10 sign mask, 0x1415E6C50 one (all `extern const __m128` in the registry). Integer splats 1, 2 and -1 are
compiler constants. j = ((int)(|x|*4/pi) + 1) & ~1 is done with andnps (float domain), j&2 with andps; the reduced
angle is zeroed where |x| >= 2^23; poly mask = ~((j&2)==0); sin sign = ((j<<29) ^ x) & sign; cos sign =
andnot((j-2)<<29, sign). Results stored with movups.

Best: 414 vs 426 bytes, same instructions, different schedule: the original loads A0 then zeroes xmm4 first, keeps
the sign mask in xmm10 (loaded before the integer 1s), loads C0 only after the three y products, and computes the
j&2 / cmpeq / j-2 mask chain after the reduction and cmpltps; ours computes the mask chain right after j.
Using the globals directly in each splat (not local copies) moved the C0/B0 loads to their first use; a local copy
of the sign mask is needed to keep it in a register.
