
## 2r-fr7q (claude), 2026-12-22 03:19:18Z

## 2r-fr7q, 2026-12-22
Push of {*pKey, *pValue} onto an engine array of 16-byte entries with the verified 0x1400AD4E0 grow inlined (member-
wise element copy needs a user operator=, else it becomes a movups). best.cpp differs in 7 bytes at the final store:
the original puts nCount in rax and the key in ecx (`mov rax,[rdi+8]; mov ecx,[r14]; shl rax,4; add rax,[rdi]`), ours
swaps them. Tried: pData + nCount, a reference, a copied index, an aggregate temporary (worse), placement new (worse).
