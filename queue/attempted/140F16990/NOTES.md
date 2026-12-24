
## 2r-m2zg (claude), 2026-12-22 13:14:37Z

Two bytes off: `lea rdx, [rsp+20h]` / `movups [rsp+20h], xmm0` of tSigns come out at [rsp+28h] (the 8 spare bytes below the cookie sit on the other side).
- `unsigned int i` in the length loop and reading the mask as `n.m128i_i32[i]` in a loop were the keys.
- With `_mm_cmpeq_ps(_mm_setzero_ps(), load)` the slot is right and the compare's registers are swapped (4 bytes); with a zero that is folded late
  (`_mm_set1_ps(0.0f)`, `_mm_and_ps(zero, zero)`) the registers are right and the slot is wrong.
- `_mm_cvtepi32_ps(_mm_set1_epi32(0))` as the zero: slot right, zero in xmm2, but the load goes to xmm1.
Tried without effect: const/ref parameters of the float checks, order of the locals, alignas, inline Any()/Mask class, result helpers, depth-2 automut.
