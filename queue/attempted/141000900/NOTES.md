
## 2r-5d28 (claude), 2026-12-22 09:39:05Z

# 0x141000900 noise gradient by forward differences (480 bytes)
Right length; everything equal but the block that builds the four points (16 lines).
- `v * float` must splat the scalar inside each multiply (the original folds the memory operand).
- Original: the point stays in xmm0 and each sum is a copy of it plus the step (order x, z, y; steps in xmm6, xmm7, xmm8).
  With raw __m128 steps the copies are right but the point sits in xmm2; with class-typed steps the point is xmm0 but the
  additions reuse the step registers instead of copying.
- Tried without effect (about 400 scratch compiles): all orders of the sums and the steps, mixes of raw and class mask and steps,
  aggregate and element-wise arrays, helper functions, references and by-value points.
