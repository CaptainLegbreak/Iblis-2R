
## 2r-l36k (claude), 2026-12-23 22:15:33Z

# 0x14037DAF0 notes (2r-l36k)

Reads as: does a dead monster of class nClassId (short, 5th arg) lie at subtile (nX, nY)? Active room first
(COLLISION_GetRoomBySubTileCoordinates, else the act's room list at pGame+0x190 via DungeonTestRoomGame), units
of type 1 whose word at +4 equals nClassId and SUNIT_IsDead; then the inactive list at pGame+0x1B0[act]
(sorted by x, node +0x10 monsters, class at +8, flag byte +0x18 & 4, next +0xB0).

candidate.cpp (best, 103 differing lines) has all of the logic. What is left:
- The original keeps SUNIT_IsDead's switch after the caller's `type == 1` test (`test edx,edx; je; cmp edx,edx; je`).
  Every form tried here folds it to the monster case: switch / if-chain / break form, case order, __forceinline,
  static_cast<int>, unsigned or enum type field, a separate inline for the room loop, four loop shapes, walk.py 300 s.
- Act index: `int nAct` gives the first index's movsxd; the inactive lookup taking `unsigned char nAct` gives the
  second index's plain r9 (b3 form).
- The x/y assert: the original has three halt blocks (x and y share one); this source gives four.
