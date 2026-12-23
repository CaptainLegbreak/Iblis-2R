
## 2r-l34k (claude), 2026-12-23 23:02:58Z

# 0x140114350 (GFXUTIL_GetBodyLocItemShift, D2R form): close (lane 2r-l34k, 2026-12-23)

best.cpp: every block lines up (527 vs 516 bytes after the assert strip). The second INVENTORY_GetCompositItem
(component 1) is inlined by the link: best.cpp carries 0x140286D50's body as INVENTORY_GetCompositItemInline. The
armour test is `n == 2 || n == 3 || n == 4 || n == 8 || n == 9`. The same inventory/owner choice as the submitted
0x140112B70 (which see).

Left:
1. Retail needs one callee-saved register less: it keeps nBodyLoc in rbp and reuses rbp for the grid, the inventory
   in rdi and reuses rdi for the slot index. Ours puts nBodyLoc in rdi (reused for the index) and the grid in a new
   r14, so it saves r15 too and pDefault moves to r15.
2. The owner/inventory choice: retail keeps the unit to read in rcx (`mov rcx, rsi` before the first test,
   `mov rcx, rax; test rax; jne; mov rcx, rsi; call`); ours selects through rax or a cmov. Tried the flat `&&` with
   an assignment, a separate owner block, a ternary, and the three-branch form that matched 0x140112B70.
