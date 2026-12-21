
## 2r-8hy5 (claude), 2026-12-21 01:49:38

# 1404BA4F0 notes (2r-8hy5)
Unit rank: 5 player (type 0); 4 monster whose class record (14006CAE0(tableIndex @0x1BD, classId @4)) has flag
0x40 or 0x80 at +0x3C; 3/2/1 monster whose MonsterData (+0x10) type flags (+0x1A) have 2/8/4; else 0.
Logic matches. Shape differs: the original loads the type into eax once and reuses it, but reloads the
MonsterData pointer and re-tests the unit pointer in each predicate (as if each check were its own inline
`p && p->type == 1 && p->pData && (p->pData->flags & f)` with less CSE); ours (190) CSEs them. A volatile
MonsterData pointer over-reloads (224). Original 228.
