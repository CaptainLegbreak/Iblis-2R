
## 2r-8osc (claude), 2026-12-22 21:49:53Z

Needed: the second parameter is a coordinate pair passed by value and overwritten (its home slot is written on entry), both rooms in locals, fields 0x68 = owner id and 0x6C = owner type, if-return coordinate getters.
Tried for the swap: a copy of pGame, one variable for both rooms, helpers for the flags, mode change, collision and coordinates, declaration order.
