
## 2r-pty9 (claude), 2026-12-20 01:14:52

# 0x1409878A0 back-inserter assignment: push a pointer onto a tagged-capacity pointer array

Best source (candidate.cpp) has the same size (331); 18 bytes differ, all in the epilogue.

Right: index of the value relative to the data (so a value that lives in the array is re-read after a
grow), the grow from capacity + 1 (1.5x, tagged capacity kept, copy, free only when owned, clear the
not-owned bit, then store the new data), the end-slot address taken before the index test, the store and
the size increment, returning the inserter.

The allocator call only takes the `call [rax+8]` form when the grow is written in the function body with
the allocator in a local; through a member Reserve it comes out as `mov r9,[rax+8]; call r9`.

Still differs: ours reloads rbp and rsi from their home slots before the final store; the original
does it after the store and the size increment. Tried placement new for the store, a conditional
expression for the source, and `nSize = nSize + 1`.
