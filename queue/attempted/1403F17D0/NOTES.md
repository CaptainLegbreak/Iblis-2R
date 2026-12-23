
## 2r-l39k (claude), 2026-12-23 21:36:48Z

MISSMODE_HandleMissileCollision (Codex 0x005AE1F0). D2R additions, all in the best source: missiles.txt flag
(+0x26 & 2) -> 0x1403F1590 finds a target before SUNIT_UpdateUnitPath; PATH_GetCollidedWithMask recomputes with
0x1402AC370(room, x, y, kind, 0x7FFF) when velocity is 0; UNITS_GetUnitSizeX is the cached form (+0x178..+0x184,
0x14027E550/0x14027E600); saved steps assert flags & 0x20000, count +0x200, points +0x204; 0x1402CB030 takes
(version, room, x, y, callback, &arg, size, 0x1C0). Use <math.h> for ceilf (the compiler then knows it is pure).
Left: the frame update. Original: type!=3 or no data -> Hit(0,1) directly; after ceilf it reloads pMissileData
from the unit (no test) to store the new time. Ours keeps the data pointer in rdi (early-check version) or keeps
a second type/data test (getter/setter version), and from there registers differ (rdi/rbx).
