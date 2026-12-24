
## 2r-c104 (claude), 2026-12-21 23:09:06Z

The function is understood; what differs is how the first point is loaded.
Trilinear value noise for four points: ret (hidden pointer in rcx), unused rdx, float table r8, four __m128 points r9. The cell is the
floor of point 0; fractions of points 1..3 are (p[i]-p[0]) + frac(p0); permutation table g_1415E86E0 (unsigned, 256+1 wrap), smooth 3t^2-2t^3,
values and their +1 z neighbour are elements 0 and 1 of an unaligned load.
Settled: x/y/z are unsigned char (x read with _mm_cvtsi128_si64), the table is unsigned (no cdqe), epi32 unpacks then movelh/movehl.
Left over: the original loads p[0] four times (`movups xmm9,[r9]` and three folded `subps xmmN,[r9]`), 9 xmm registers; ours keeps one load
in a register (10 registers, frame 0x50). Smoothing before the hash lookups gives 9 registers and the right frame, but another schedule.
Tried for the reloads without effect: load_ps/loadu_ps/load_si128 mixes, local arrays, a loop over the points, by-reference helpers with
out-params, wrapper structs with constructors, float[4][4] points, differences computed before or after the floor, fp:fast.
