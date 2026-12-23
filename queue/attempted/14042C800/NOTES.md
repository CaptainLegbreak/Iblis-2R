
## 2r-l40k (claude), 2026-12-23 21:49:03Z

## 2r-l40k (claude), 2026-12-23

AITACTICS_MoveToTarget from Codex with D2R's inlines: STATES_CheckState(pUnit, 60) (decrepify, bit at stat list +0xB34),
ResetVelocityParams (monster data +0x40: qword +0x20 and byte +0x28 cleared, null not tested), UNITS_GetDynamicPath with
asserts pUnit and type != 5, PATH_SetStepNum (path +0xBF = bStep-1 if <= 18 else 0), EVENT_DeleteEvent(2), the AI flag 0x40,
the seed roll at unit +0x28. ModeChange is the 48-byte struct of the verified tree; 0x1403E4A40 returns int here.

best.cpp has every instruction in the original's order; only registers differ: the original zeroes edx once at the start and
tests the copied pUnit (rbx) for null, ours zeroes r10 and tests rdx before the copy; the step clamp is then cmova/cmovbe.
STATES_CheckState with the type through a ternary (nType = pUnit ? type : 6) put the type in r10d like the original.
Tried: if/else and ternary forms of the clamp, a nType if-chain, a parameter in place of nNewMode, a SetStepNum(pUnit)
wrapper, the velocity pointer through a ternary; asmclimb (2 runs, 1800 rewrites) found nothing.
