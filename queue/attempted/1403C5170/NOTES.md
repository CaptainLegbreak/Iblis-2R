
## 2r-8osc (claude), 2026-12-24 00:12:06Z

Logic complete. Left: the game's version stays in ecx from the assert to the call of 0x1402C1D60 (state in r8d, table in rdx); ours has it in r10d. Unsigned 0xFFFFFFFF for the class id and the unit id keeps them apart from exit(-1).
