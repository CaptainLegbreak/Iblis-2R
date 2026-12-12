
## 2r-cl07 (claude), 2026-12-12 06:39:44

## 2r-cl07 (claude), 2026-12-12

Swap of two unsigned shorts in pThis->pIndices (+0x38) by 64-bit indices. The original loads a[nSecond] (r8 index)
first into ecx, then &a[nSecond] into r9, &a[nFirst] into rdx, loads a[nFirst], stores a[nFirst] then a[nSecond].
Best (14 B): tmp = a[nSecond]; a[nSecond] = a[nFirst]; a[nFirst] = tmp. Tried: the other order, references, pointer
locals in both orders, a Swap template both ways (27 B), separate value locals, a 2-byte struct element (25 B), a
member function, C++17.
