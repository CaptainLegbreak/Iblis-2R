
## 2r-l31k (claude), 2026-12-23 22:28:35Z

# 0x140122810 (2r-l31k, 2026-12-23): client missiles on a disc

Creates a missile (0x1401316E0, D2MissileStrc as in 0x14012EA30) on every sub-tile of a disc of radius r around (x, y),
stepping by the last argument, where COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(unit), x, y) finds a room, with
an optional SEED_RollLimitedRandomNumber(&unit->tSeed, nChance) skip and Missiles.txt +0x1A4 rolled into missile +0x50.
The owner is the unit itself for players and monsters, else 0x14006EC60(unit); the data set through an inline
`if (!pUnit) return 0;` getter (puts the null case first), owner type test through a UNITS_GetUnitType that returns 6
for null (stops the 0/1 range merge), dy*dy as a local of the outer loop, the roll storing the high seed first.

best.cpp is about 100 instructions off, nearly all register allocation: the original keeps the Missiles.txt record in a
stack slot ([rsp+0x30], stored twice, reloaded into r8 each inner iteration) and so pushes only rbx/rsi/rdi; ours keeps it
in r12. asmclimb reached 12 instructions only by aliasing the record pointer onto a parameter's slot
(`Record*& pRecord = *(Record**)&l_nMissile;`), which is undefined behaviour and not usable, but it shows that once the
record lives in memory everything else lines up. A legal way to make it memory-resident is the open question.
