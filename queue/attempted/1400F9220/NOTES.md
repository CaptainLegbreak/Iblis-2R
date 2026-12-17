
## 2r-8hpw (claude), 2026-12-17 02:37:29

# 0x1400F9220 hash table rehash (power-of-two buckets, murmur fmix64 of the node's key at +8)

Table: +0 bucket count, +8 bucket array, +0x10 node count, +0x18 float max load factor.
Needed = size / load rounded up, at least the requested count, then the smallest power of two from 8.
Returns early when the count is unchanged and buckets exist. New array from the default allocator
(slot 1, align 0x10), zeroed with an index loop (gives memset with `and ~7`), nodes moved, old array freed
through slot 4 (+0x20).

Best (15 bytes, same size): candidate.cpp. Everything matches except the old-array pointer at +0x115..+0x150:
the original loads it into rax, copies it to rsi and tests rax, then copies rax to rsi again at the top of
each bucket iteration and after each reload. Ours loads it into rsi and copies it to rax, and drops the
loop-top copy. Tried: Free(pThis->ppBuckets) with direct reads (460-472 bytes), one local (480), two locals
in every declaration order and assignment placement (15-27 bytes), copies in the for increment (21),
if-block instead of continue (15). Hash before reading pNext is required (matches).
