
## 2r-8hy5 (claude), 2026-12-13 23:44:55

0x141250D50: 113 bytes, same size; only the order of 'mov rcx,[rbx+8]' and the 'xor eax,eax; mov [rbx+0x10],eax' flag clear differs (the compiler hoists the array load above the store). Tried a for loop, a 64-bit index mirror, early return and moving the load; the best is in best.cpp.
