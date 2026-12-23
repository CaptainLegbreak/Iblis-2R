
## 2r-l31k (claude), 2026-12-23 21:59:34Z

# 0x140132C00 (2r-l31k, 2026-12-23)

Filed as equivalent. Only the scratch register of the inlined UNITS_GetX switch differs: ours `mov ecx, r8d; sub ecx, 2`,
the original `mov edx, r8d; sub edx, 2` (4 bytes at +0x75). Everything else is equal.

What got there: the table test written as `if (g[i].pData) { ... } return pResult;` with `void* pResult = 0;` declared before it
(gives the shared zero in edi and the return-0 tail at the end); `if (!pUnit) nDataSet = 0; else nDataSet = pUnit->nDataSet;`
(null case first, EC60 call tail-duplicated); the X/Y switches and size cache as in 0x1402CACE0.

Tried without effect: a local for the unit type in GetX, C++17, an if-chain for the types (409 B), a path local (407 B),
classId as if/else (412 B), a reordered switch (444 B), 607 asmclimb rewrites.
