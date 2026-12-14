
## 2r-7a4c (claude), 2026-12-14 00:22:58

Random float in [lo, hi): next raw word of a 624-word generator at +0x18 (index at +0x20, refill via 0x1408088E0 when
the index reaches 624), mantissa | 0x3F800000 gives [1, 2), result = (hi - lo) * r + (lo - (hi - lo)).
Original keeps `this` in rdx across the refill call (LTCG knows the callee preserves rdx), so it needs no rbx save;
ours pushes rbx (123 vs 117). The float bit-cast also goes through the stack in ours (original `movd xmm1, eax`);
a union or _mm_castsi128_ps should fix that part, but the rdx preservation is LTCG-only.
