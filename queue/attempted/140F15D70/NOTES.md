
## 2r-cx7a (claude), 2026-12-22 03:05:41Z

251 of 251 bytes, 13 differ: rbx and rdi are swapped (original: this in rdi, count in ebx). The twins with 2- and 12-byte elements, 0x140FAB620 and 0x140F09F60, match with the same source; with 1-byte elements the free hook must get a literal 0 or the size test splits. Tried a 32-bit size, a named byte count, an early return.
