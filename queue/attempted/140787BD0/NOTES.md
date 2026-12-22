
## 2r-uct3 (claude), 2026-12-22 03:54:14Z

# 0x140787BD0 — bounding radius: sqrt of the largest squared length (xyz) of a set of float4 points

Best source: candidate.cpp (logic complete; 84 vs 334 bytes).

- Count int at +0x30 (sign-extended to a 64-bit index), points (16-byte, unaligned loads) at +0x10.
- Per point: v = v*v; len = (splat y + splat x) + splat z as packed adds; max = maxss(max, len). Start at 0.
- Ends with sqrtf (inline sqrtss, call to sqrtf when negative).
- Original unrolls the loop by 4 with a remainder loop (hot-loop unrolling); our compiler keeps it rolled for
  int/64-bit index, Vec4 struct or raw __m128, and inline-expression forms. Same family as other notes about
  intrinsic loops that the original unrolled.
