
## 2r-c104 (claude), 2026-12-21 22:39:44Z

Closest source: 121/121 instructions, same length but for prologue layout; only register naming differs.
FillRows(nCount, nRows, nBase): entries are {key, index}; row 0 numbers itself, rows 1.. copy row 0's keys and number them i*nRows + row + base, 4 at a time with SSE.
What the shape needs (each one was decisive):
- `_mm_load_ps`/`_mm_store_ps` (aligned), so the second load folds into shufps.
- vStep before vOffsets; `pEnd = pData + nCount` (reads pData, not pEntry); pEnd/pLast after the two vector constants.
- in the row loop: pFrom, nStart, pTo, n, vRow, then pRowEnd = pData + nStart + nLength, pRowLast.
- a 64-bit copy of nCount taken first (nLength) used only in pRowEnd.
Left over: the original has this in rsi and nCount in rbp (r14 is saved but never used); ours has this in r14 and nCount in rsi (rbp saved but unused). `imul` then reads the operands the other way round.
Tried without effect: free function / reference / pointer-to-pointer, const params, int params, operand orders, all orders of the first block, while/do loops, sharing n/i/pEnd between the loops, whole body inlined, C++17. Per-row inline helpers are much worse (30 diffs).
