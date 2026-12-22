
## 2r-fr7q (claude), 2026-12-22 03:16:34Z

## 2r-fr7q, 2026-12-22
Erase by key on the index-chained hash map of the verified 0x140B493E0 (same struct and murmur3 finaliser): unlink,
--nCount, move the last entry into the hole (16-byte copy) and relink it (its link found by a second search), copy
its next index. best.cpp is 19 bytes short with the same blocks: the original reloads pEntries (`mov rdx,[rcx+8]`)
at the top of every iteration of the first search and computes idx*4 into rbx before the key compare (pNext is
added after it); ours hoists pEntries into a register. Tried: a FindLink helper for both searches, early-return
search loops, an entry-pointer local.
