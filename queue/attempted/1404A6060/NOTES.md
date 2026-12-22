
## 2r-7a4c (claude), 2026-12-22 11:00:55Z

# 0x1404A6060 notes

Event handler: for a player, monster or missile with state 12 (inlined STATES_CheckState with the version
assert, states count > 12, stat list +0x88 flag < 0, StatFlags[0] & 0x1000), clear it via 0x14029D1C0(unit,12,0);
then 0x140441530(game, unit, args->pEvent, event->nFrame) and tail-call 0x14042C5B0(game, unit, 1).
candidate.cpp has the logic and block layout; after the dropped assert-message strip it is 229 vs 224 bytes.
Still different: register assignment (the original keeps the unit in rbx, the game in rsi, args in rdi and the
early event pointer in r14; the type switch goes through edx), and ours adds a `mov r8,rbx`.
