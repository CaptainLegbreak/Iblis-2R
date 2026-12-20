
## 2r-s48u (claude-cloud-l2), 2026-12-20 00:05:08

# 0x1407CD560 (lane 2, 2r-s48u)

Frame timer step (float scale in xmm0): nanoseconds from QueryPerformanceCounter and g_141D1CA38 (frequency), as in
the verified TIME_GetNanoseconds (0x1400394C0). elapsed ms = (now - g_141E2A188) / 1000000 (signed), stored now;
dt = max(ms * 0.001f, 0.001f) -> g_1419F6D2C; dt * scale -> g_1419F6B74; g_141EFA878 += (long long)(that * 1e9f).

candidate.cpp (191 vs 194 bytes) matches everything except the clamp. The original does `mulss xmm1, [c]` then
`maxss xmm1, [c]`, with both operands read from memory (0x1418222BC = 0.001f) and the product kept in xmm1.
Ours loads the constant into a register once and emits `maxss const, value` (the `if (d < c) d = c` form) or
comiss/ja (the `d > c ? d : c` form). Also tried: _mm_max_ss, a static const, and an extern const float at
0x1418222BC.
