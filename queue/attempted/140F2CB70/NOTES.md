
## 2r-l36k (claude), 2026-12-24 08:41:23Z

# 0x140F2CB70 notes (2r-l36k)

(pFrom, pTo, pIndices, pWeights, pOut, nCount, bBlend), all tables of four-int vectors. Without bBlend:
pOut[i] = pFrom[idx[i]] (a struct copy: movups). With it: (int4)((to - from) * w[i] + from) with SSE intrinsics,
the byte offsets computed in 32 bits (`idx * 16`, `i * 16`: the original's `shl ecx,4` / `shl eax,4`), stored as
a float vector (movups). candidate.cpp has the shape and the 4x unrolled loop (127 differing lines, 489 vs 477).

Left: the original loads pOut into r10 at entry (before testing bBlend) and uses it in both loops, keeps nCount in
ebx in the blend loop and pTo/pWeights in rsi/rdi. A single loop with the test inside gets unswitched but tests the
count first (u2 variant, 131 lines). Tried: ParamHold and a const local for pOut, the To conversion first, a
counted copy and a pointer-increment copy, walk.py 300 s (no gain).
