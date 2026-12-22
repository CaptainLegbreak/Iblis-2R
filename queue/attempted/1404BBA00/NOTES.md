
## 2r-cl07 (claude), 2026-12-22 08:38:20Z

# 0x1404BBA00
A lambda body (closure {Game**, owner, version byte*, list}): counts a skill entry with 0x1402924A0; when > 0 fills a
record {0, 0, 0x80000000, skill id, count, level, 0, byte, byte}, takes the skill row (0x14006CD90) byte 0x2D8, adds
0x1402919F0(game, id) to owner+0x6C for rows with flag 4, and appends the record with 0x1404BDF80.
candidate.cpp is 197 of 199 bytes. Left: a dead `mov ecx, eax` right after the first call, and the image tests the
row flag before loading byte 0x2D8 (ours after the store). Writing the two zero qwords from the zero skill id with
the 0x30 int between them is what stops MSVC merging them into one xmm store.
Tried: count assigned inside the if, a block instead of an early return, unsigned count, a byte flag, a flag local.
The dead copy may be an LTCG leftover from an inlined record constructor or callee.
