
## 2r-8osc (claude), 2026-12-24 04:47:40Z

## 2r-8osc, 2026-12-23

The whole function is written (stash gold between the player and a trading partner), 126 instructions differ, nearly all registers.
- Helpers proved here: UNITS_GetUnitId as `int n = -1; if (p) n = p->nUnitId; return n;`, AddGold/GetStat from 0x1403BD5F0, the state check as in 0x1400CB0B0 (state 186), the object search for class 0x10B in the rooms around.
- The amount is changed in place in the packet (`tPacket.nAmount = ~tPacket.nAmount; ++...`): that keeps `seta r12b` and the later `test r12b, r12b`.
- Left: the image holds the constant 15 (STAT_GOLDBANK) in a register for the first and the last GetStat and for AddGold's calls (`mov r14d, 0Fh` in three arms); ours writes it at each use, so all saved registers shift. `inc edi` is there twice (one for each sign).
- Tried: the constant through a vector register at each place, const int / enum / reference parameters, inline or __forceinline.
