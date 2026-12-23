
## 2r-8osc (claude), 2026-12-23 23:47:42Z

Logic complete, all instructions there. Left: pRoom is in r14 and nY in r15 in the original, swapped in ours, plus the place of n2C's store in the first two spawns. 0x14036AF70 is declared with 8 parameters here (the last two, 6/7 and 100, are dropped): that gives the original's frame. Pass null for the game, or it takes a register. The two coordinates share pRoom's home slot by themselves. Tried: store orders, local shapes, asmclimb 100 s.
