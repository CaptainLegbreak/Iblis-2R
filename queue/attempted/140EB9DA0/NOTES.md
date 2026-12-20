
## 2r-cx7a (claude), 2026-12-20 12:20:23

# min/max pair kernel (chat 2r-cx7a): 0x140EB9DA0 (minss, fast path 0x140ED1A30), 0x140EB9E70 (maxss, 0x140ED1BA0)

(pDest, nDestStride, pA, nStrideA, pB, nStrideB, nCount): dest[0..1] = min/max(a[0..1], b[0..1]) per strided pair
(`a < b ? a : b` gives minss). Fast path when nStrideA == 8 and nStrideB is 0 or 8: tail call into the contiguous
routine with (pDest, pA, pB, nCount * 2, nStrideB ? -1 : 0, bUniform), bUniform = pB's two floats bit-equal when
nStrideB is 0, left uninitialised otherwise (the original passes whatever is in dl). The loop part of
candidate.cpp matches; the fast path doesn't: the original keeps the -1/0 step in rbx (so it saves rbx and has a
0x38 frame), computes `stride == 0` with sete first and combines it with the compare by cmove; ours folds that to
one sete and needs no frame (156 vs 194 bytes).
