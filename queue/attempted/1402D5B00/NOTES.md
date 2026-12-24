
## 2r-l35k (claude), 2026-12-24 02:55:36Z

# 0x1402D5B00 notes (2r-l35k, 2026-12-24)

- candidate.cpp is the logic as the original has it, 352 B against 350 B, and only register choice differs (plus a 2-byte length change from it).
  Original: ppOwner in r15 (r15b is later reused for bFirst), nItemType2 (-1) in r14, nBodyLoc1 in bpl, nBodyLoc2 in dil, pItem in rsi.
  Ours: ppOwner in rbp, nItemType2 in r15, nBodyLoc1 in r14b, bFirst in bpl.
- What got the -1 into a register at the top as in the original: `int nItemType1 = -1;` set inside `if (pMonStats)` together with nItemType2,
  and the type id in the item block defaulting to `nItemType2` (the original's `mov edx, r14d`). Writing bFirst inside the if/else folds the null path away.
- No change from declaration order of the three locals or from reading `*ppOwner` in place.
- A 5-minute permute walk reached 10 bytes only with filler (loops, barriers, wrapper structs); none of that is worth submitting.
- Callee 0x14022CD00 (item has type) is still open; declared as int (D2UnitStrc*, int).
