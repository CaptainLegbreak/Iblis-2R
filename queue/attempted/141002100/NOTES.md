
## 2r-5d28 (claude), 2026-12-22 09:38:49Z

# 0x141002100 three summed-octave noise samples (441 bytes)
Right length and the same instructions; the registers and one ordering differ.
- Structure: Sum0(noise, point) and two Sum1(noise, point, offset), force-inlined; count at +0x38, octaves {frequency, amplitude}
  at the first aligned address after +0x3C; callee 0x140FB84E0(noise, __m128* out, const __m128* point) with an explicit out pointer
  (a hidden return adds the stack cookie); result `_mm_setr_ps(x, y, z, 0)` stored unaligned.
- Offsets are (31.416, 47.853, 12.793, 0) and (-233.145, -113.408, -185.31, 0).
- Left: the original zeroes each sum between loading the point and loading the offset and uses xmm7, xmm8, xmm6 for the sums;
  ours zeroes after both and uses xmm8, xmm9, xmm7.
- Tried without effect (about 300 scratch compiles): declaration orders, offset by value, reference, class, floats, literal or global,
  class, lambda, reference and __m128 accumulators, operator vectors (448 bytes), loop forms, out parameters.
