
## 2r-l26c (claude), 2026-12-23 15:25:28Z

Every instruction and block is right; what differs is registers (28 lines): the points are in r14d, the count in ebp and pGame in r13 in the
image, ours have ebp, r12d and r14; the version, the level and the limit pointer are in r8d, r8d and rdx, ours edx, edx and r8 (the same swap
as in 0x14048AA00). What gives the shape: the version assert twice in the level cap needs lane 22's form (`if (Max(n, 0) < GetMaxLevel(p->tableIndex))
return Max(n, 0); return SKILLS_CapSkillLevel(n, GetTables(p->tableIndex));`, the version read from the unit both times: with a local the second assert
folds away); `if (nClass <= 7) return ...; return 0;` in the count; an empty loop in the branch that sets flag 2 keeps `or [mem],1; or [mem],2`.
Argument 0 of 0x14031DD40 is dropped (two calls, neither sets rcx; the body writes rcx before it reads it): needs a table entry before this can pass.
About 100 forms of the cap, the count, the loop and one-member structs tried.
