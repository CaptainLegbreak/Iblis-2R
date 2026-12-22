
## 2r-oahk (claude), 2026-12-22 10:34:06Z

# 141349F60 notes (2r-oahk)
- Same size; index, node and next node sit in r14, rdi and rbp where retail has rbp, r14 and rsi (and saves an rdi it never uses). The table's array read through a small struct (`AtA` here) is what frees rbx for the array.
- With the node kept in a second variable (`pOld = pNode; pNode = pNode->pNext;`) and the array read through `AtS{...}[i]` the index and array registers are right too, and only a `mov` moves from the loop's end to its top. That form is the closest (58 of 66 lines).
- The node's Destroy() is 0x141349E30's.
