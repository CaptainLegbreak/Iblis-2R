
## 2r-6yyw (claude), 2026-12-22 13:34:09Z

# 0x1405E0A90 clear global tables: near miss (409 of 416 bytes)

Logic is complete: clear the shared-pointer array at +0x38 of every 0x98-byte element (0x1404D9940 over
[pData, pData + nSize), nSize = 0), reset the two global shared pointers (object/count globals at 0x141D39D48 and
0x141D39D38, counts at +8; load the count, null both, then release), destroy the elements with 0x1405E21C0 and
zero the count, then free every chain node of the hash table at 0x141997408 (bucket count 0x141997400) through
the engine allocator, null each bucket, and zero 0x141997410.

What helped: separate globals for each shared pointer's object and count (the original addresses each one
directly and stores them with two 8-byte moves, not one 16-byte store).

What's left:
- The element loop: the original walks one pointer at element+0x40 and compares `ptr - 0x40` with the end; ours
  keeps the element pointer and the +0x40 pointer apart, which costs rsi, so rsi is saved at entry instead of
  only on the hash-table path. Tried: index loop (worse), while loop, reference to the inner array, cached end.
- The last weak-count release tests `old - 1` with `lea/test`; ours compares `old` with 1. Writing it as
  `_InterlockedExchangeAdd(..., -1) - 1 == 0` does not change it.
