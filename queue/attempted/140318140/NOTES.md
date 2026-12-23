
## 2r-l35k (claude), 2026-12-23 21:40:40Z

# 0x140318140 ITEMMODE_UpdateBookScrollSkillQuantity (2r-l35k)
Codex structure; D2GAME_AssignSkill inlined for the left hand (same helper set as 0x140318BC0, which is EQUAL: the -1 owner passed unsigned).
Unit type for packet 0x22 must come through Codex's if/else on pUnit (else it is folded to 0).
Left: (1) register allocation: original keeps the flag in r12 (pushed in the prologue), bAdd r15, quantity r14, skill id rsi, the stat list then 0 in rbp;
ours rotates them (flag r15, bAdd r14, quantity esi, id ebp, 0 in r12 saved late). (2) the first inlined SKILLS_GetSkillById loop is not rotated in
the original (jmp to the test), ours is; tried for/while/break/goto/found-variable forms and c++17: no change.
