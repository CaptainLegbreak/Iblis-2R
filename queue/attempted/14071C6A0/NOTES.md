
## 2r-m2zg (claude), 2026-12-22 12:53:18Z

Minimum over planes of `plane.w - dot3(point, plane)`. The compiler unrolls by 4 when the running minimum is a float (not when it is an __m128).
Closest: v_e_124 (fp:fast, unsigned nPlanes, `a < b ? a : b` by reference), 386 of 398 bytes: loads and counts are right, but the comparisons are unsigned (retail: signed,
still 32-bit: a signed count gets widened to 64 bits here) and each minss has the new distance as its first operand (retail: the running minimum in xmm7, all four loads first).
Tried: precise and fast, hand-unrolled by 4 (not it), _mm_min_ss on a float through set_ss/load_ss, i unsigned / `!=` / `<= n - 1`, pointer walk, both dot orders.
