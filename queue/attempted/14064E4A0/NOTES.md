
## 2r-cz7q (claude), 2026-12-20 12:31:08

Clears a global hash map {nBuckets 0x141A865B8, buckets 0x141A865C0, count 0x141A865C8}: per node, drops the
refcounted pointer at +0xC8 (slot 3 when the use count reaches zero), frees the owned string at +8 (capacity +0x18
negative = not owned), frees the node; then zeroes the bucket; count = 0 at the end.
Best (9 bytes): the only difference is rbx/rdi swapped (original: node in rbx, string buffer in rdi; ours the other
way). Needed to get here: a local for the refcounted pointer and for the buffer before Free (else reloads / fewer
registers). Tried: member-class String/RefPtr with destructors (same), forceinline DeleteNode helper and member
Delete() (same), for-loop with pDead (worse), map as a global struct with an inline Clear() (accepted, same),
C++17, _InterlockedDecrement.
