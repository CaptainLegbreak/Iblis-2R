
## 2r-cl07 (claude), 2026-12-22 13:13:13Z

# 0x140F1C1F0

Result: DIFF (338 vs 359). Quad index generator: splat the base vertex, A = base + 0x1416CEE20, B = base + 0x1416CEE30; for each pair of quads write A, A + C40, A + C50, B, B + C40, B + C50 (constants at 0x1416CEE40/50) and step A and B by 0x1416CEE10; an odd last quad writes A's three vectors. Streaming stores (movntps) when the output is 16-byte aligned, movups otherwise. End pointer = out + quads*12 - 24. Neighbour 0x140F1C1B0 (verified) writes the first three vectors.
Remaining difference: register allocation. The original keeps the three constants in xmm6/xmm7/xmm8 (three saves, frame 0x38) and A/B in xmm4/xmm5; ours keeps two constants in volatile registers and saves only xmm6 (frame 0x18).
Tried: constants as const locals, step via _mm_load_ps, templated per-quad helpers.
