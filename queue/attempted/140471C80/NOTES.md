
## 2r-c104 (claude), 2026-12-23 07:04:54Z

Logic right. The original keeps nSkillId in r13 and spills the move mask to [rsp+70]; ours does the reverse. With noalias on the callees the masks and
nSkillId stay in registers and the game is spilled instead. In the original the arguments of the first clear call (x, y, old mask, unit) are loaded before
the test of the path's unit type. Tried 5 forms of the two masks, 3 of the player test, 4 of the footprint helper.
