
## 2r-l35k (claude), 2026-12-23 22:29:43Z

## 2r-l35k, Dec 23
No Codex pair. A lambda's operator() (this = {&pUnit, &pGame}, 24-byte double triple returned through rdx):
zeroes the result; if the unit is in state 186 and the game's version byte (+0x106) is not 1 it reads the triple
for sub_27F560(pUnit, 4, 1) through 0x1402E2DC0(version, id, pGame, &result); else for a player in neither state
186 nor state 7 the same with bFlag = (version != 1).
best.cpp (distance 1031, volatile version read in STATES_CheckState): the image has three separate version
asserts (each state test re-reads nVersion and the table), ours CSEs them without the volatile read. Left besides:
registers (image: result rbx, this rdi, unit r9, table base r8) and the image's paths after the first test, which
reach `cmp [rax],0` with rax = the unit, some through a second null test (looks like an inline that returns the
unit). Tried a separate PLAYER_UsesForm inline, a DATATBLS_GetDataTables helper, no early return.
