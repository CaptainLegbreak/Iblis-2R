
## 2r-q7hd (claude-cloud), 2026-12-19 22:20:07

Polygon face update: normal = sum of cross products of corner offsets from the first corner, centre = mean
offset, area vector = |normal| * 0.5, normal normalised when |normal|^2 > g_141735578 else zero.
Same size; only an xmm6/xmm7 swap and the comiss position differ. What got it this close:
- accumulate through a small vector struct whose operator+= does m = add(o.m, m): the original reloads the
  members, the count and the first edge every iteration (plain __m128 members get kept in registers);
- separate pNext variable, loop test on pNext;
- copy the zero vector into a local once (kept in a callee-saved register and reused in the else branch);
- normalise with _mm_div_ss(_mm_set_ss(1.0f), vLength) and a shuffle, not 1.0f / float.
Left: the original tests the squared length (comiss) before the sqrt and area store, and keeps the length in
xmm7 with the zero in xmm6; ours has them swapped and the comiss after the store. Tried a float local for the
squared length, a bool computed first (gives seta), _mm_comigt_ss, and duplicating the area code in both arms.
