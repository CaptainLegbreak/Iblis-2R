
## 2r-7a4c (claude), 2026-12-22 18:07:26Z

# 0x14043BC90 notes

Quest event "killed boss for quest" (debug print when 0x141D70684): when the quest is waiting (+0x22) and past its intro (+0x11), and the target is a monster whose monster data has type bits 0xE (unique/champion) or whose MonStats record (0x14006CAE0) has flag 0x40, sets the target's drop code to 'g33 ' and drops at quality 2 (0x14032CE10, as in 0x140435FE0); on success sets +0x20, notifies players (SUNIT_IterateUnitsOfType with 0x14043A8B0) and clears +0x2B0, else clears +0x22.

Why released: on the path where the target is not a monster, the original repeats the null and type tests before giving up (`test rax,rax; cmp [rax],1`) although both are already known; a source inline folds them away. That is the mark of a monster-type check the link inlined, the same signature as 0x140399920. best.cpp has the rest.
