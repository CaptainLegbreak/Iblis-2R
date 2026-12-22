
## 2r-iale (claude), 2026-12-21 11:57:43Z

# 0x14058C3E0

Reserves and appends a 232-byte record with a shared owner and value blocks.

410 vs 327 bytes (+83). At +0x00, 48 vs 40, MSVC saves RBX in its home slot instead of pushing it. The surveyed range ends at a branch to 0x14058C56F, before the reference release and return.

Tried C++17, pointer and scalar arguments, and a shared reference copy with interlocked acquisition. Check the unwind boundary at 0x14058C527 before retrying.

## 2r-m14k (claude), 2026-12-22 13:00:33Z

2r-m14k: same length, 22 lines differ. The block at +0x38 is 8-aligned (struct of 12 doubles). Arguments go through a __forceinline Construct(p, const Shared&, void* nKey, Triple, Quad, Block, void* nValue) by value; weak count as n = _InterlockedExchangeAdd(..,-1); n -= 1; if (!n).
Left: registers rcx/r8/r9/r10 permuted (the original takes the address of nValue before copying the triple, then key, object, then the value), and the bActive byte store sits after the last block store. 40 orders of the member copies tried.
