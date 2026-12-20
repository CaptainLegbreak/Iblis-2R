
## 2r-uct3 (claude), 2026-12-20 00:39:29

# 0x140A2C8D0 append a pointer that may live inside the array (twin of 0x140A5A260)

Best source: same length (306); 11 bytes differ, all in the last few instructions. The original stores the value
and increments nCount before restoring rbp (`mov [rcx],rax; inc [rdi+8]; mov rbp,[rsp+0x50]`); ours restores rbp
first. Everything else matches with: index = pValue - pData taken before Reserve(nCapacity + 1), the destination
address taken before the alias check, `if (index < nCount) pValue = &pData[index]`, and the grow written as
`nNew = (cap >> 1) + cap; if (nNew < nRequired) nNew = nRequired;`.
Tried: placement new with a ternary source, a source pointer local, an item struct, unsigned index.
