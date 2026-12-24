
## 2r-8osc (claude), 2026-12-24 02:47:38Z

# 0x14033CD20 (2r-8osc, 2026-12-24)

All instructions right; five long-lived values are in other saved registers. Original: pGiven r14, pSecond rbp, pItemIds+1 r15, pHeld r12, pTaken+1 r13; ours pGiven r13, pSecond r14, pItemIds+1 rbp, pHeld r15, pTaken+1 r12. The gotos with nResult and undo labels that fall through give the block order. noalias on the three callees changes nothing. Filed as equivalent.
