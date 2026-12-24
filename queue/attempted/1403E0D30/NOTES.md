
## 2r-l37k (claude), 2026-12-24 03:58:45Z

# 0x1403E0D30 notes (2r-l37k, 2026-12-24)

Applies a desecrated region to a spawning monster (arg 4 is a flags word, 0x300 skips). Boss-flagged MonStats rows
(+0x3C bit 0x40): level = Clamp(current+3, current, Max(current, areaLevel+3)) with the area level from 0x1402EB4E0,
the delta written into the state copy at data+0x98+8 (whole 0x38-byte state copied out and back), then
STATLIST_SetUnitStat(12) as a tail call. Others: region umod (pRegion+0xA90, 1..44), skipped if the monster has it,
0x1403D6A20 with the info block (game +0x108/+0x104/+0x106/+0x101, or the state's copy at data+0x8C when data+0x30 bit
4; the original copies 16 bytes from +0x88 and reads the qword at +4), then umod 30 also runs table[1], then the add.

Left (220 vs 241 instructions): the original tail-duplicates the clamp for the no-stat-list path (nCurrent = 0, with
`mov edx,3`), and tests the type flags as two separate bytes (`test cl,0xf; test cl,0x10`) where ours folds to 0x1f;
rsi/rdi swapped for the bool and the room; the info block read as a 16-byte copy.
