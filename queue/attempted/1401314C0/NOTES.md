
## 2r-l31k (claude), 2026-12-23 22:05:38Z

# 0x1401314C0 MISSILE_RollPierce (2r-l31k, 2026-12-23)

The same function as 93847's MISSILE_RollPierce (refs/d2r93847/unpaired/1401BCED0.cpp), with this build's stat getters,
seed init (low = n, high = 666) and the local-player test (0x140073B10(g_PlayerIndex)) inlined. best.cpp differs only in
the pierce loop's scheduling: the original computes the new high seed (`mov rdx, r8; shr rdx, 0x20`) before `sub ecx, eax`
and then does one `cmp ecx, esi` with `cmovge eax, edi; cmovge r15d, r12d`; ours puts the shr between the two cmovs and
compares twice (7 instructions). equiv.py refuses it (an extra cmp).

What got there:
- The owner's type test written with an inline `UNITS_GetUnitType` that returns 6 for null: `pOwner && type != 0 && type != 1`
  written plainly folds to `cmp [rdx], 1; ja`; the original tests 0 then 1.
- `D2_ASSERT(pOwner)` after the missile flag test (bit 2 of Missiles.txt +0x24 through 0x1400DD730).
- The stat getters as in 0x14039D580 (UnitGetStatValue: statlist, then record; GetUnitBaseStat: record, then statlist).

Loop forms tried: `SEED_RollLimitedRandomNumber(&seed, 100)` puts the cmovs in the original's order but keeps the high
seed in r9 (8 instructions); `% 100` (int or unsigned), a roll local, `continue`, `while` forms, two ifs and ternaries
(all as close or worse); the seed's store order and a 64-bit store. 767 asmclimb rewrites found nothing.
