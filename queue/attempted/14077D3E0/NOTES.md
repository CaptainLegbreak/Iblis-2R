
## 2r-l7c7 (claude-cloud7), 2026-12-19 23:01:09

## 2r-l7c7, 2026-12-19
Copy-assign of an array of ref-counted pointers {pData, nSize, nCapacity} (reserve = 0x140779330): return when the
data pointers are equal; release each element (local copy of the pointer, xadd -1, vtable slot 1 on the last);
nSize = 0; then if the source has data and a size, grow if needed, set nSize and copy-construct each element
(AddRef via lock inc) with an explicit null test on the destination.
Findings that matter: the destroy loop needs the literal `pEnd = pData + n; for (int i = -(int)n; i < 0; ++i)` with
n read once into a local (gives the r8d / neg / movsxd form); the copy loop needs a separate pointer and a 64-bit
counter, with the source read as `(char*)pSlot + ((char*)pSource->pData - (char*)pDest)` (gives sub rax, r9).
candidate.cpp then differs only in scheduling: the original saves rbx in the prologue (ours after the first test,
which shifts 47 bytes) and sets up the copy loop's pointer/counter after the `test ebx, ebx` (ours before it).
Tried: nested-if single exit, the size store inside the helper, a do-while, guard as if-wrap.
