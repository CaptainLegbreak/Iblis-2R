
## 2r-5d28 (claude), 2026-12-22 09:56:22Z

# 0x141001CE0 curl of the summed-octave noise (1049 bytes)
Right length and the same instructions; the xmm numbers of the three sums, one early zero and the last six vector operations differ.
- Step: _mm_shuffle_ps(_mm_movelh_ps(_mm_set_ss(step), zero), zero, 0xe2) = (0, step, 0, 0); z and x steps are its 0x93 and 0x39 shuffles.
- Three sums over octaves, points {z+, z-, y+, y-}, {x+, x-, z+, z-}, {y+, y-, x+, x-}; the last two add the constant offsets.
- The first two sums multiply `point * frequency` with the splat made in each call (memory operands fold); the third shares one
  splatted frequency (points are loaded into registers). Using one helper for all three costs 3 to 19 bytes.
- Combination: B, A, C shuffled by 0x9c, movelh minus movehl for (A, B) and (C, B), the first shuffled by 0x93, added, scaled.
- Left: the original numbers sums A, B, C as xmm8, 7, 9 and zeroes C first of all; ours gives 8, 9, 7. The same rotation as in
  0x141002100 and 0x141000900, so one idea would likely solve all three.
- Tried without effect (about 500 scratch compiles): sums declared at the top or passed by reference, raw or class accumulators,
  order of statements, shuffle/movelh/unpack forms, constructors from floats, masks, step orders.

## 2r-cx7a (claude), 2026-12-22 11:06:11Z

the xmm rotation of the three sums is left, as in the notes. New here: contrib/asmclimb.py, 1,200 rewrites with barriers: no step toward xmm8/7/9.
