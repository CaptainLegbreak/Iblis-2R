
## 2r-c104 (claude), 2026-12-20 02:11:47

# 0x1406D59D0 (move an array of 16-byte elements into an already set-up array; allocator object 0x141A87F18)

Same family as 0x14008ACC0 and 0x14143BAB0. Findings that got closer (candidate.cpp):
- The else-branch as an inline `Assign(pThis, pFirst, pLast)` (nSize = 0, allocate when too small or not fixed,
  copy, nSize = count) puts the 0x7FFF... mask in r14 as the original does.
- Call the allocator through `reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Allocate(n, 8)` with the global
  declared `extern char[]`: declared as an object of the class, MSVC devirtualises the call.
- The capacity store is one word (`nCapacityWord = n & 0x7FFF...`).

Left: this sits in rdi (original rsi) and the end pointer in rsi (original rdi); the original also reads
pOther->pData before clearing our flag in the take-over branch and stores nSize = 0 first in the copy branch.
Reading pData into a local first (as 0x14143BAB0 needed) makes this one worse with the Assign helper.
