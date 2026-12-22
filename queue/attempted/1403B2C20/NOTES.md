
## 2r-7a4c (claude), 2026-12-22 12:24:25Z

# 0x1403B2C20 notes

D2Game: applies the unit's current skill (Unit+0x100 pPath -> +0x18 pFirst): its skill id (txt word), its
level (+0x38) plus bonus levels from 0x140292180(unit, skill, 0) when +0x44 is -1, clamped to
0..tables+0x1500->[0], then 0x1403B1DF0(game, unit, id, level, 1, 0, 0) and
0x1403B2AB0(game, unit, id, level, unit+0x12C, 0). Asserts the unit.

candidate.cpp has the same blocks and shrink-wrapped saves. Still different: register assignment (the
original keeps unit/game in rbx/rbp and id/level/clamped in r14/edi/esi; ours unit/game in rdi/rsi) and the
prologue save slots that follow from it. A separate clamped variable didn't change it.
