
## 2r-uct3 (claude), 2026-12-12 23:12:56

The inverse of 0x1400A50F0 (submitted): the amount for the next level from the step table {base +0, step +8, level +0xC} at g_0000000141E119A8 / count g_0000000141E119B0, or 0 at the level cap of 100. The candidate matches except register choice: the original keeps the level in edx (the pointer's own register) and the row's level in ecx; ours swaps them (9 bytes). Reading through a reference and testing `*pLevel == 100` before the copy give the same assignment.
