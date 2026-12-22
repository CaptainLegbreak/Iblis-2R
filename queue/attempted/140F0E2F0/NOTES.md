
## 2r-cl07 (claude), 2026-12-22 06:08:40Z

# 0x140F0E2F0 notes (2r-cl07, Dec 22)

The destructor of {shared ref +0x00, array +0x08, shared ref +0x58, array +0x60}, in reverse member order (the last reference destroys and frees the object, with the free hook as a tail jump). It is the same family as the matched 0x140F53FE0 and 0x140F54090, whose sources this candidate reuses.

candidate.cpp is 300 bytes against 300; only 6 bytes differ. The original saves rbx in the home slot +0x10 (and restores it from [rsp+0x38]), ours uses +0x08; rsi shifts the same way. The same shift shows up in 0x140F47F40 and 0x14104EEF0, as if the original had one more saved register that was dropped later. Tried: a local copy of the shared pointer, direct member use, a reference alias.

It looks systematic for this family: when the last release ends in the free hook's tail jump, the original leaves home slot +0x08 unused. A dead null store after the release, before or after the free, does not reproduce it.
