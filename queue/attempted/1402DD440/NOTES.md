
## 2r-s48u (claude-cloud-l2), 2026-12-13 09:33:20

Closest: candidate.cpp (MISSILE_GetData + SetSkillLevel/SetSkill inlines, then the table call). Control flow and
size match; only register choice differs (original keeps the level in eax and the skill in eax+r10d, ours uses r8d/r9d).
Plain `if (p && type==3 && p->pData)` setters give a shorter body (74 B) because the first load is not hoisted.
Tried: ternary / negated getter, indexing the table twice, a local for the index, __forceinline. All give the same code.
