
## 2r-c104 (claude), 2026-12-23 00:38:03Z

Shape is right; read first for its neighbours 0x1404280A0, 0x1404278F0 and 0x140427BC0, which do the same.
- 0x14036AF70 takes eight arguments (the last two are an act and a source line, as in D2MOO's QUESTS_GetFreePosition). 0, 6 and 7 are dropped and reviewed. Pass nullptr for the
  game (any real value keeps a register busy) and non-zero constants for the last two (a zero borrows the zero register); the frame then has the original's size.
- The free room and the portal share one slot (+0x78): a union does it; two locals never share, not even in inline helpers.
- Left: the second D2_ASSERT(pUnit) (inside the "say so on the unit" part) is there in the original, while ours folds it into the first; with that, rsi's save goes back to the
  prologue. Finding what keeps the second assert should finish all four.
