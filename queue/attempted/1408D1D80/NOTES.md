
## 2r-8hpw (claude), 2026-12-19 23:29:58

# 0x1408D1D80

std::copy of 32-byte records into a back inserter over a growable array {pData, nSize, nCapacity:63, bNotOwned:1}.
PushBack keeps the aliasing check (index of the source in the array), grows to
`nCapacity + (nCapacity + nCapacity/2 >= nCount ? nCapacity/2 : 1)` with nCount = nCapacity + 1, allocates through
sub_140BB4BD0() slot 1 (size, 0x10), copies with a pointer loop over a precomputed end, captures pOld = pData before
testing bNotOwned, frees through slot 4.

Needs `// iblis: std:c++17` (C++14 orders the allocator call's this/vtable loads differently, 58 bytes off).
Best (best.cpp): same size, 12 bytes differ at +0x92: the capacity bitfield store. The original computes
`new ^ raw` (mov rax, rdi; xor rax, r10), ours `raw ^ new` with the mov hoisted above the cmov.
Tried: several forms of the growth expression (ternary arm order, if/else, a helper, std:c++14), masking nNew,
member reads vs locals. None moved the store.
