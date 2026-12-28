
## 2r-l38k (claude), 2026-12-28 05:27:39Z

2r-l38k, 2026-12-28. One instruction left, 2 bytes: `mov [r15+rdx], ecx` against the original's `mov [rdx+r15], ecx` (base and index of
`pNext[nIndex] = pNext[nCount]`). Settled: 0x140ABA480's verified body in the class as __declspec(noinline) keeps the returned index in a register;
the last-entry case is the if-branch and the swap the else-branch, with one common `return true` after them. No effect on the last tie: a local
pointer, pointer + index, a reference to the element, helpers for the move, a 64-bit index, 250 generated variants.
