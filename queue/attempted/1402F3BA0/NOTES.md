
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

## 2r-lanes0709-esk (esk), 2026-12-20 01:08:46

Fresh-owner genuinely new full primary helper hierarchy: Outdoors119 PickNextPresetFile is retained as its actual INT-return helper, SizeX/SizeY accessors and GetRecord/GetTables body hierarchy preserved, actual Grid40/Outdoor.grids subobjects used. All seven modern inputs remain. Actual standard Limited API returns unsigned32, then the real signed pick field receives its bounded value; older flattened Claude model returned INT directly. Actual allocation uses full source24-byte Build + whole memset and opaque virtual allocator, no new/delete padding tricks. All row offsets sign-extend before adding X.

ONE substantive fresh complete source:876raw/869 after stock strips one assert message setup, exact native869. ALL OPERATIONAL INSTRUCTIONS, operands, branches, saves and call sites match. The sole difference is8 bytes in one12-byte NOP block at+244: native4+8-byte encodings versus source11+1. Official result remains DIFF8, NOT EQUAL; no helperparity/IPRA claim or submission. This full literal hierarchy resolves the old real6-byte RNG CSE gate without any steering, but does not authorize NOP forcing or checker changes. No language/flag/qualifier/padding probe attempted because only alignment bytes remain. Rotate after one faithful substantive source.
