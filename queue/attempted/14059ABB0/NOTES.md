
## 2r-pty9 (claude), 2026-12-19 23:23:29

# 0x000000014059ABB0

Looks up two strings for (kind, b, c) in a table of 0x118-byte rule entries (masks at 0/4/8, string+length at 0x10/0x18 and 0xC8/0xD0): outputs start as the table's defaults (+0x18, +0xD0), kind 13 is treated as 0, the first entry whose three masks have the bits set overrides each output whose length is non-zero. If either result is null or empty, the same search runs on a second table and fills only the missing outputs.

Best candidate (358 vs 345) has the right control flow, frame and stores. The difference is the bit tests: the original loads each mask and does `bt reg, reg` for all three, and resets kind with an in-place `cmove r8d, eax`. Ours puts kind in a new register with cmovne and then hoists `1 << kind` out of both loops (`shl` + `test [mem], reg`). Tried `(mask >> n) & 1` (372), `_bittest` on the field (337, but `bt [mem]` and an extra null check with a returned pointer), `_bittest` on a local copy (401, spills), a bool helper, a ternary reset and unsigned kinds (all 358).
