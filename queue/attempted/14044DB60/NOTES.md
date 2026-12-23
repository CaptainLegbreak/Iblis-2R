
## 2r-l40k (claude), 2026-12-23 22:29:44Z

# 0x14044DB60 SKILLS_SrvDo047_CloakOfShadows (lane 2r-l40k)
best.cpp is the full D2R body (14 passive stats, 6 aura stats, the area callback is 0x14044D9D0, the remove callback
0x1403AEE60). Compiled as is, the only differences are:
1. nSkillId sits in r15 where the original has r12 (the passive loop counter is r15 there, r12 here).
2. The two stack arguments of 0x1403ACFE0 that LTCG dropped (stores at [rsp+0x40]/[rsp+0x48]).
match.py's dropped-stack-argument pass recompiles without them, but that copy has a 0x10 smaller frame, so its
displacements are shorter and the compiler pads the first loop with 1 byte where the original has 6. room() doesn't
redo loop padding (stackargs._rewrite says so), so it stops 1 byte short (988 against 989) even though the real build
has the right padding. Needs either the tool to redo loop padding or a source whose no-argument copy pads like the original.
Order of the curse fields: read dwAuraLenCalc into a local first, assign nLength from a local, read dwPassiveCalc[0]
before storing nLength (see best.cpp); that gives the original's argument order.
