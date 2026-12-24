
## 2r-l35k (claude), 2026-12-23 22:10:30Z

## 2r-l35k, Dec 23
best.cpp (distance 1020, 590 vs 617 bytes after the dropped assert string): every instruction matches; only block
order and one duplicated call differ. Signature is (pGame, pUnit, pGoldPile). The owner path inlines
PLRTRADE_AddGold; the last else is Codex's explicit `else if (pUnit) {...}` copy (that gives the image's
duplicated STATLIST call with `jns` back into the first copy).
Left: the image puts the first copy's AddStat as fall-through into `if (nRemaining > 0)` (drop, then `test rbx;
je assert; jmp sound`), and the shared SetStat(0) block and the AttachSound block after the else path. Ours keeps
SetStat(0) inline in the first copy and AttachSound right after the drop. Tried: combined or split SetStat
conditions, inverted add/set order, nested if/else with the owner case last, party test inverted, assert inside
AttachSound, a second `if (nRemaining > 0)`, an early return. None moved the blocks. Possibly PGO block order.
