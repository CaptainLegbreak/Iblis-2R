
## 2r-ai7z (claude), 2026-12-23 21:08:08Z

# 0x1404A8F20: AITHINK_Fn075_QuillMother
Equal but for registers around the call that orders the minions. The original leaves pUnit in rdx until that call (no `mov rdx,rbx`) and has nDifficulty in ecx; ours copies pUnit back and has it in edx.
The if/else for `bCombat` after the order is needed (two returns lay the calls out the other way round), `UNITS_GetUnitGUID` returns unsigned, and 0x1403399D0 is noalias as in 0x140462C90.
None of the solved AIs has nDifficulty in ecx; 0x1404A0CF0, 0x140497A70, 0x1404A7A90, 0x1404B2A20 and 0x140492DD0 have it too and probably share the cause.
