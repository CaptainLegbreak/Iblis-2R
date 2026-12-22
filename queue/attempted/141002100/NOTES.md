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
