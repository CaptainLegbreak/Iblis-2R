
## 2r-7a4c (claude), 2026-12-22 03:45:06Z

# 1410D4100: counts the listed triangles (9 floats each) whose corners fall below an interpolated
# level (`cmpltps` on {p0,p3,p6,level}, movemask, and table 0x1416D1D88: bit 0 = some corner below,
# >>1 = some corner not below). It then blends two segment areas by those counts and scales the
# result by params +0x18, plus +0x14.

candidate.cpp: 332 bytes against 327. The loop body matches instruction for instruction.

These forms are needed:
- A 9-float struct for the 64-bit `lea rcx,[rax+rax*8]` index.
- `pSlope + nIndex` as a pointer.
- Counts stored in memory and converted with `cvtdq2ps` from a movss load. Done through
  IntToFloat(&n) via `_mm_cvtepi32_ps(_mm_castps_si128(_mm_load_ss((float*)&n)))`.

What's left:
- The prologue: rbx gets a home slot in ours where the original saves it only around the loop.
- t sits in xmm6 in ours (xmm4 in the original).
- The tail keeps the result in xmm6 in the original.

Expression orders tried: separate += steps gave 308; product first and a single expression gave
332.
