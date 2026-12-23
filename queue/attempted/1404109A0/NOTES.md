
## 2r-l26c (claude), 2026-12-23 20:32:11Z

## 2r-l26c, Dec 23
Registers, slots and all instructions equal. Left: the order of the assert blocks. The image has the last switch case's (447) first after the `ret`, ours has it last
(a short `je` there, 4 bytes). With SetQuestState written `if (p) { ...; return; } D2_ASSERT(false);` the order is right, but the shared epilogue then moves up behind
the NPC 251 branch (12 bytes more). Constant-first compares (`430 == nMessage`) are needed, `for (p = pControl ? pControl->pLastQuest : nullptr; ...)` in
GetQuestData, and locals nY, nX, pRoom (in that order) before 0x1403B4430. The zero for 0x14035E2F0's unused argument needs the stand-in, whose 64-byte size guard
(tools/match.py, `<= 64`) stops it here: ten removed `lea rdx` alone are 70 bytes.
