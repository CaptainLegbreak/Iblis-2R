
## 2r-c104 (claude), 2026-12-23 20:20:50Z

## 2r-c104, 2026-12-23
PLRMSG_GetPotionManaPercent. The bytes are equal with one labelled empty loop after `nFrameMultiplier += ...` (best.cpp); without it the original adds the two values in ebp (`add ebp, esi`) and ours makes a new one (`lea eax, [rsi+rbp]`), everything else being equal. Tried without a loop: 30 forms of the last expression (operand order, locals, casts, a sum over two statements, a separate frame count). Submit it if the owner allows such loops (docs/handoff/verifier-requests.md, 19:06); names of three members still need the tree's.
