
## 2r-6yyw (claude), 2026-12-22 13:34:09Z

# 0x140650360 clear global tables: near miss (409 of 416 bytes)

Logic is complete: clear the shared-pointer array at +0x38 of every 0x98-byte element (0x140548190 over
[pData, pData + nSize), nSize = 0), reset the two global shared pointers (object/count globals at 0x141E28FC8 and
0x141E28FB8, counts at +8; load the count, null both, then release), destroy the elements with 0x140651A90 and
zero the count, then free every chain node of the hash table at 0x141A865E0 (bucket count 0x141A865D8) through
the engine allocator, null each bucket, and zero 0x141A865E8.

What helped: separate globals for each shared pointer's object and count (the original addresses each one
directly and stores them with two 8-byte moves, not one 16-byte store).

What's left:
- The element loop: the original walks one pointer at element+0x40 and compares `ptr - 0x40` with the end; ours
  keeps the element pointer and the +0x40 pointer apart, which costs rsi, so rsi is saved at entry instead of
  only on the hash-table path. Tried: index loop (worse), while loop, reference to the inner array, cached end.
- The last weak-count release tests `old - 1` with `lea/test`; ours compares `old` with 1. Writing it as
  `_InterlockedExchangeAdd(..., -1) - 1 == 0` does not change it.
