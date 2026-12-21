
## 2r-8hy5 (claude), 2026-12-21 00:57:51

# 140F0C320 notes (2r-8hy5)
Copy of an array of byte buffers {pData, nSize @8, nCapacity @0xC}: outer zeroed (qword at +8), reserve via
140816520(this, n), set nSize, then placement-new copy each element: zero pData, nCapacity, nSize (in that order),
then if src has data and bytes and 140F0C530(dst, n) succeeds, set nSize and memcpy.
Needs a class placement operator new (noexcept) to get the original's null check on the element pointer.
Index loop (pDest[i], pSrc[i]) with a count-down counter gets the unmerged p/cap/size stores. Best 254 vs 218:
the original keeps the induction pointer on &dst[i].nSize (rbx) with rdi = rbx-8, loads src count before testing
src pointer, and has no pre-loop count test; register assignment differs (PGO/regalloc).
