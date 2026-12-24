
## 2r-8hpw (claude), 2026-12-19 23:35:01

# 0x140E4DA40

Element-wise signed 32-bit minimum: (int* pDst, const int* pA, const int* pB, unsigned nCount, unsigned nFlags,
bool bRepeatB). End = pDst + nCount; pB steps by nFlags & 0x30 per 12-int block. bRepeatB loads pB once as a 4-lane
vector. Then a 4-int tail loop (pB steps 16 in both modes) and a 1-int tail with movd.
Lane min = or(and(mask, a), andnot(mask, b)) with mask = cmpgt(b, a); and before andnot in every loop.

What the bytes say about the source:
- Loads are movups and folded into pcmpgtd/pand: a load as _mm_loadu_ps cast to integer (deref of __m128i gives
  movdqu).
- 3-vector block stores are movups, the 4-int tail store is movdqu: the blocks store a 48-byte struct copy
  (struct of three __m128), the tail _mm_storeu_si128. Storing __m128 or a 16-byte struct gives movdqu.
- Non-repeat loop: a copied as a block with pA advanced right after the copy (all three a loads, then add rdx), b
  read in place. That loop now matches up to register and schedule order.

Left: the repeat loop. The original loads only a2 into a register, folds a0 and a1, keeps vB in xmm5 and saves
xmm6/xmm7 only in the non-repeat branch (sub rsp, 0x28). Ours either folds all three a (pA in the for header, vB in
xmm6 saved in the prologue) or loads all three (pA in the body). Tried per-vector stores (movdqu), pA after the store.
