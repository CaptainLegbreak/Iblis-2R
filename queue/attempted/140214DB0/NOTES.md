
## 2r-l32k (claude), 2026-12-23 21:35:10Z

# 0x140214DB0 INV_AppendBlockChance (chat 2r-l32k)

The source in best.cpp is equal but for register choice (tools/equiv.py: EQUIVALENT, filed in queue/equivalent/).
Inlined: STATLIST_UnitGetStatValue (stat 20), SKILLS_GetHighestLevelSkillFromSkillId (Holy Shield 117, body from
0x1402C0E60), STATES_CheckState (state 101: count > 0x65, list flags < 0, StatFlags bit), SKILLS_GetSkillLevel with
SkillLevel.h, and the 1024-byte copy of the format (as in 0x14009D100). The player's data set is read once into a
local (the last call takes it from ebp).

Left: the original has pPlayer in r14, the data set in ebp, the skill level in esi; ours rsi, r14, ebp (the three
callee-saved locals of the player block rotated). Tried: locals for the class and data set, pPlayer const and by
reference, one-member structs for the level and data set (worse), the skill id by value, automut depth 1 and 2,
lambdas (not inlined at this size).
