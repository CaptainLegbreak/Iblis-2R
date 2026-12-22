
## 2r-cl07 (claude), 2026-12-22 06:04:01Z

# 0x140F96A30 notes (2r-cl07, Dec 22)

The destructor of {shared ref +0x00, inline-or-heap array +0x08, array +0x58}: the arrays go in reverse order, then the shared ref (the last reference destroys and frees the object, with the free hook as a tail jump). It is the same family as the matched 0x140F53FE0 and 0x140F54090, whose sources this candidate reuses.

candidate.cpp is 228 bytes against 228; only 3 bytes differ. The original saves rbx in the home slot +0x10 (and restores it from [rsp+0x38]), ours uses +0x08 ([rsp+0x30]). The same shift shows up in 0x140F47F40 and 0x14104EEF0, as if the original had one more saved register that was dropped later. Tried: a local copy of the shared pointer, direct member use, a reference alias.
