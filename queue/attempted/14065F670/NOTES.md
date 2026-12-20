
## 2r-q7hd (claude-cloud), 2026-12-20 00:12:52

# 0x14065F670 notes (lane 2r-q7hd)

Zeroes +0xBA308, then clears an MSVC-style deque at +0xC3A68 (proxy, map, map size, offset, size; 8 elements of
40 bytes per block) whose elements are buffers freed through 0x140BB4BD0 when their capacity at +0x10 is not
negative. candidate.cpp: deque struct with Begin/End iterators, GetBlock, an inline DestroyRange and Clear().
Wrapping the clear in the deque member fixed the store order (the +0xBA308 store first). Left: the original
copies the loop offset into rcx once per pass and derives the block copy (rdx) inside the loop; ours keeps two
copies (rdx and rcx) made at the loop edge, 3 bytes longer. Tried slot-first / block-first deref, a GetBlock
member, the last iterator by reference, an element pointer local.
