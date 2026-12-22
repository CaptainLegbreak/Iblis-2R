
## 2r-cl07 (claude), 2026-12-22 06:58:48Z

# 0x140EAD480 notes (2r-cl07, Dec 22)

Float stream op (cmpleps xmm1, xmm0) of the 140EABB50 template. Strides are in bytes and are either 4 (packed) or 0 (one value). Signature: (float* pDest, unsigned nDestStride, unsigned nCount, const float* pA, unsigned nAStride, const float* pB, unsigned nBStride).
- Packed destination with both sources packed: an addps loop over four floats while pDest <= pEnd - 4, then one more addps whose lanes 2, 1 and 0 are stored for the 3, 2 or 1 floats left (switch fall-through).
- Packed destination with one packed source: tail call to sub_140EAF200(pPacked, pScalar, pDest, pEnd). That helper adds a broadcast scalar to the packed array.
- Anything else: a scalar loop over all three strides.
The bools are kept as sete bytes and combined with `|` and `&`.

candidate.cpp gets the bool tests, the SIMD loop, the remainder switch and a non-unrolled scalar loop. The original reaches sub_140EAF200 by two tail jumps from a push-only frame. MSVC here makes ordinary calls under a shadow-space frame whenever the scalar loop is not unrolled; it tail calls once only when it unrolls the loop, and that is 546 bytes. Tried loop shapes (<, !=, while, do-while under if, one expression, intrinsic loads), early-return order and the dispatch written four ways.

0x140EAC050 (subps; helpers sub_140EAF3F0 and sub_140EAF460, since subtraction needs an order) and 0x140EAC550 (mulps; helper sub_140EAF7E0) are the same template with the same problem.
