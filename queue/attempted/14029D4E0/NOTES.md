
## 2r-8hy5 (claude), 2026-12-14 18:34:56

# 0x14029D4E0
Returns 1 if any dword of the bit array from sub_140255130(pUnit) is non-zero, looping (tables[pUnit->nSlot]->nCount(+0x2D0) + 31) >> 5 dwords; 0 otherwise. Unit and version asserts share one assert block. The original re-reads pUnit->+0x1BD and re-checks both asserts on every iteration (32-bit signed compare), i.e. the getters were inlined late by LTCG after loop optimisation; a normal compile hoists them. LTCG late inlining.
