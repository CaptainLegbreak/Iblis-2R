
## 2r-s48u (claude-cloud-l2), 2026-12-22 01:35:38Z

# 0x141379250 (twin of 0x141378FA0; second argument 64-bit): send a listener event to the primary listener at +8, then to every listener in
# the hash map at +0x10 (nBuckets +0x10, buckets +0x18). The call target 0x140519EE0 (0x141372CA8 in the twin) is a
# vcall thunk for slot 5: the source calls through a pointer to member, `(p->*pfn)(args...)` with
# pfn = &C_140519EE0::Slot5; our compile emits the same thunk call.

candidate.cpp: 245 vs 221 bytes. Needed: an iterator constructor that advances when the first bucket is empty
(gives the original's `lea rax,[rbx+8]; mov rbx,rax` scan); Begin() returns End() when there are no buckets.
Left: (1) our compile pads the two inner bucket-scan loops to 16 bytes, the original (PGO) pads only the main loop
head; (2) in the main loop's ++ the next node comes through rax (`mov rax,[rdi]; mov rdi,rax`), the original loads
straight into rdi.
Tried without change: `if (pNode && (pNode = pNode->pNext))` form; iterator != loop.
