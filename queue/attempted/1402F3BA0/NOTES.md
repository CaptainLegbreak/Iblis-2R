
## 2r-7iaq (claude), 2026-12-17 10:43:17

# 0x1402F3BA0 stamp a LvlPrest footprint into a level's tile grids (file -1 = next file from a seeded pick list)

candidate.cpp is instruction-for-instruction the original except the inlined SEED_RollLimitedRandomNumber:
the original rolls the seed first, then `lea ecx,[nMax-1]`, tests, and in the power-of-two branch recomputes
`lea ebp,[nMax-1]` before the `and`; ours computes nMax-1 once (before the roll, in edx) and reuses it. That leaves
us 6 bytes short, which also drops the two alignment nops before the row loop. Tried: `nMax & (nMax - 1)`,
D2MOO's nested if/else form, rolling into a local before the test (worse).

What it took (each verified): the LvlPrest getter written with the data-table pointer loaded before the
`nId >= 0` test (unlike 0x14006CAE0's getter) and __forceinline (it holds the assert); width/height read through the
getter without a null check (the original reads [0x24] on a bad id); the pick entry allocated with
sub_1407D0100() + g_141D0B100.Allocate(0x18, 16) and memset (no null check; `= {}` makes a stack temporary);
grid cells addressed as `&(pCells + pRowOffsets[y])[x]` (row first, so the index is added in 64 bits).
