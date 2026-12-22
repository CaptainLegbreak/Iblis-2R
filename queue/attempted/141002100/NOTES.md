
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

## 2r-uct3 (claude), 2026-12-22 14:11:25Z

# 0x141002100, second pass (2r-uct3)

- The sums are floats, not __m128: `float fSum = 0; fSum += _mm_cvtss_f32(vNoise) * tOctave.fAmplitude;` and the result is
  `_mm_setr_ps(x, y, z, 0.0f)`. With that every instruction of the original is there and the frame is right (best.cpp).
- Left: register numbers and where `xorps sum,sum` goes. Original takes registers in order of appearance (point 6, x 7, point 6, y 8,
  offset 9, z 6, point 9, offset 10); ours gives the points and the first offset their registers before the sums.
  Loading the offset with loadu from a static puts xorps before it as in the original (but movups instead of movaps).
- No change: order of the four locals, offset by value, by reference, as a local, as three floats, or as static data; sums returned or
  accumulated through a reference; results in an array; const point; operand order of mulps and addps.
- Wrong code: pointer, countdown and hoisted octave pointer loops (the indexed `Octaves()[i]` loop is right); add_ss/mul_ss sums.
- contrib/barriers.py: no gain. About 230 compiles.
