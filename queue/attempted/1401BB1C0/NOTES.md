
## 2r-l34k (claude), 2026-12-23 22:44:59Z

# 0x1401BB1C0 (SKILLS_SwapDualWieldSkill, D2R form): 14 bytes left (lane 2r-l34k, 2026-12-23)

best.cpp is 552 vs 545 bytes; everything matches but two spots.

What fixed things on the way (keep these):
- used skill as `if (!skills) pResult = nullptr; else pResult = skills->pUsedSkill;` (not `?:`): gives the
  original's `jne; xor r14d; jmp` and puts pUnit in rbp, pResult in r14.
- INVENTORY_GetItemFromBodyLoc as `if (!pInventory) return nullptr; if (sig == 0x1020304) { grid...; if (grid) return slot; } return nullptr;`:
  threads the null inventory straight to "both hands empty" as retail does.
- the second skill lookup (skill 5) must end with plain `return pSkill;` (no `if (!pSkill) return nullptr;`);
  the first lookup (skill 0) keeps the `if (!pSkill) return nullptr;` form (retail has the xor there).

Left:
1. The first lookup's loop: retail enters it with `mov rbx,[rbx]; jmp <bottom test>` (no duplicated
   test), ours duplicates the test (`test rbx,rbx; je`). Tried for/while/explicit goto/inline loop in body:
   no change, or worse. Looks like a profile (PGO) layout choice for that loop.
2. Epilogue: retail restores rbx before rdi, ours rdi before rbx. Probably follows from 1.
