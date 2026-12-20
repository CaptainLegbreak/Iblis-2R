
## 2r-cz7q (claude), 2026-12-20 12:58:17

Dense hash map erase (Map_140B34440: bucket heads +0, 16-byte entries +8, next links +0x10, nBuckets +0x20,
count +0x24): Find (0x140B34440) gives index + link; unlink; count-1; if the index is not the last, find the link to
the last entry (inline copy of Find's loop on the last key), move the last entry into the slot, relink it, copy its
next link. Returns true/false.
Best source matches except register choice: the original keeps the found index in r11 and the last key in rdi
(saving rdi/r14 only on the move path); ours puts the index in edi and the key in r11 (prologue then saves rdi).
Needed: count via `nLast = nCount - 1; nCount = nLast;`, and `Entry* pEntry = &pEntries[nIndex]` taken before the
decrement (gives the early r10 = index*2). Reading tFound.nIndex directly instead of a local is worse.
