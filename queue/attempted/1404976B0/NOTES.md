
## 2r-7a4c (claude), 2026-12-22 19:06:29Z

# 0x1404976B0 notes

Monster AI: asserts the unit, rolls the unit seed (+0x28), then with the slot option (+0x24) starts slot 4
(0x1403E5120, target into the record's +0x10, then 0x1403E4A40(game, &rec, 1)) when roll % 100 is under the slot
chance (monstats +0x9C[diff]); without it uses 0x14042C800(game, unit, target, 2, 0, 0, 1, 7) when roll % 100 is
under +0x90[diff]; otherwise waits +0x96[diff] (0x14042C5B0 tail call).

best.cpp: same blocks (the slot record must not contain char arrays, or /GS adds a cookie). Left: the original
stores the seed's high half before the low half and computes `% 100` separately in each branch; cl stores low first
and computes the modulo once before the branch, so registers differ throughout. Tried: reading both halves first,
modulo inside each condition. Callees 0x1403E4A40 and 0x14042C800 are still open.
