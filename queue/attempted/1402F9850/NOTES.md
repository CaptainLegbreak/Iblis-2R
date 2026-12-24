
## 2r-8osc (claude), 2026-12-24 04:47:40Z

## 2r-8osc, 2026-12-23

Best source: 32 instructions differ (or 52 with the simpler shape).
- In the image the block behind the owner lookup (test rbx; je; 0x1402F1B50; switch) stands behind the function's `return 1` epilogue; ours has it in line. An empty loop before `if (pOther)` gives the test, a separate `pSource = pOther ? pOther : pPlayer;` gives the right registers (game r15, source r14), but not both with the block at the end.
- Tried: five shapes of the lookup, the lookup result in a local, the case order, the item lookup in other shapes.
