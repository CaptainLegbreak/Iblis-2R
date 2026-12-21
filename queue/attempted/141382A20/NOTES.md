
## 2r-8hy5 (claude), 2026-12-21 04:38:17Z

# 141382A20 (callback over first member and hash map values)

Signature (pThis, void(*)(void*, unsigned short), unused r8, const unsigned short*).
Buckets count +0x10, array +0x18, nodes {pNext, pValue}.

Best: iterator struct with pNode read first (`it.pNode = *pThis->ppBuckets` before
ppBucket/ppEnd), which fixes the rsi/rdi roles. 20 bytes left, all jump threading:
the original's first bucket scan exits to the `test rdi; je` re-check, and after the
call it does `mov rdi,[rdi]; test rdi; jne call` with no rax temp. Tried plain loops,
operator++ and a split NextBucket; same 20 bytes. Likely PGO layout.
