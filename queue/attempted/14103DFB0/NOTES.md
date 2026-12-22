
## 2r-8hy5 (claude), 2026-12-22 13:13:17Z

## 2r-8hy5, 2026-12-22
Max of a stream of 2-float values, the same SIMD shape as 0x14103D230 (twelve lanes a step, masked tail from
0x1416D1CF0): three accumulators start at 0x140EDB560() (-inf) broadcast, Op is _mm_max_ps, and the tail
selects (and/andnot/or) between max(v, load) and v under the mask; the result is max(r, shuffle(r, 0x4E)) with
x = lane 0 and y = lane 1. A uniform stream returns its one value. best.cpp reads the stream bounds before the
three calls and takes the end by reference in Reduce (so it is stepped back in place and kept in a copy, as in
the original); it is 357 vs 356 bytes, the rest is register choice (original: result pointer in rbp and pushed,
end copy in r14; ours swaps them, so the frame and the shrink-wrapped saves differ). An explicit result pointer
and automut did not help.
