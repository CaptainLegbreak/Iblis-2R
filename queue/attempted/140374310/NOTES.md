
## 2r-l40k (claude), 2026-12-24 03:23:23Z

# 0x140374310 (2r-l40k): object spawn count for a room's level

best.cpp is the whole function (413 vs 407 bytes before the LTCG passes). Two things differ:
- the room data flag test: the original loads the flags into ecx and does `and ecx, 80h; jne`; ours compiles to
  `test byte [rax+0A8h], 80h`. A helper returning the masked value didn't change it.
- the town check reads the level id again from pRoomEx->pLevel in the original (so rdx stays live and the data
  table base goes to r9); ours reuses r8d. A separate getter for the second read didn't change it.
0x14023D330's third argument is the level id still in r8 from the first read, so it is passed explicitly.
