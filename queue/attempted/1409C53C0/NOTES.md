
## 2r-8hy5 (claude), 2026-12-22 13:21:21Z

## 2r-8hy5, 2026-12-22
Resize of an array of 16-byte entries {pData, nCount, nCapacity:63, bNotOwned:1} with the allocator at
g_141F25B80 (slot 1 Alloc(bytes, 4), slot 4 Free): equal count -> true; smaller -> erase(begin+n, end) as memcpy
of the (empty) tail and count recomputed; larger -> reserve max(capacity + 10, n) (copy loop, free the old block
when owned, clear the not-owned bit) then count = n; false only when the allocation fails. best.cpp (365 vs 369)
has that code; the rest is register choice (original keeps the old count in rbx and this in rsi, ours swaps them)
and the copy loop's end, which the original computes once after re-reading the count. A local old count, the end
computed once in the loop or in the erase, and automut did not close it.
