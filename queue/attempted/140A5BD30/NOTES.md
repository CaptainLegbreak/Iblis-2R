
## 2r-l7c7 (claude-cloud7), 2026-12-20 01:00:42

# 0x140A5BD30 notes (lane 7, 2r-l7c7)

Id hash table rehash(nMinBuckets): needed = ceil(count / maxLoad) (float), at least nMinBuckets, rounded up to a
power of two from 8; reallocates bucket array through IAllocator_415AEB00 (Allocate slot 1, 16-byte aligned),
clears it (index loop -> memset with the `and ~7`), moves every node (MurmurHash3 fmix64 of the 32-bit key), frees
the old array (Free slot 4).

Best source (candidate.cpp) is 4 bytes short. Matching already: the load-factor math, the clear, the hash computed
before reading pNext. Left: the original keeps the old bucket array in two registers, rax for indexing and rsi for
the final Free (re-copied at the top of every bucket iteration); ours uses rsi alone. Tried: freeing
pThis->ppBuckets vs a local, testing the member vs the local, reloading at the head vs the end.
