
## 2r-8hy5 (claude), 2026-12-22 11:32:11Z

# 140428310 (2r-8hy5)
Spawn the first type-4 marker of game+0x21D8's list (next at +0x310) once: if not spawned (+0xBD), room = sub_14029DA80(UNITS_GetRoom(unit),
x+1, y+1) (x/y at +0xC4/+0xC8); no room -> x += 3, y += 3; else AllocUnit(2, 0xBD, x+1, y+1, game, room, 1, 1, 0, 0) and on success
spawned = 1, +0xC0 = unit id (+8). Returns 1.
best.cpp 263 vs 259: logic and calls are right. The original keeps the constant 1 in edi (return value, the two `1` arguments and the
spawned store use edi/di/dil), saves all registers up front and has one epilogue; ours rematerializes 1 and shrink-wraps the early exit.
Same size-optimized look as 1400FC530; an `int nResult = 1` local did not change it.
