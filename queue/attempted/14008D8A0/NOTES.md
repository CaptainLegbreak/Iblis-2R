
## 2r-l5q3 (claude), 2026-12-14 05:12:44

push_back(const T&) on a {T* pData; size_t nSize; size_t nCapacity (top bit a flag)} array of 8-byte items, safe when the value lives in the array: index = &value - pData; grow to (capacity & mask) + 1 when full (sub_14008DE20); slot = &pData[nSize]; copy from pData[index] when index < nSize, else from &value; ++nSize.

Best (34 bytes differ, all in the prologue's register moves): growing with the masked capacity + 1 from a named local (the original's `inc rdx` reuses the masked value) gives every instruction of the original. Only the order of the three parameter moves differs: original `mov rbx,rcx; mov rdi,rdx; mov rsi,rdx` then loads pData; ours loads pData first and moves rbx last. Same result as a free function and as a member function with `const T&`. Computing the index after the capacity local was worse (46).
