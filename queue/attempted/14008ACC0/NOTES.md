
## 2r-c104 (claude), 2026-12-20 02:08:21

# 0x14008ACC0 (move an array of 16-byte elements into an already set-up array)

Same function family as 0x14143BAB0 (see its NOTES), with trivially copied 16-byte elements and `std:c++17` (the
Allocate vtable load order). candidate.cpp gives the original's instructions and length 258 vs 259; the new
capacity must be one whole-word store (`nCapacityWord = nCount & 0x7FFF...`) through a union with the 63-bit field
(the bitfield assignment XORs twice).

Left: register allocation only: the original keeps the 0x7FFF... mask in r14 (pushed) and this in rsi (saved in the
home slot), the count in rbp, the end pointer in rdi; ours swaps them (mask rbp, this rdi, count r14, end rsi).
Tried bitfield or word stores in either branch and a word sign test.
