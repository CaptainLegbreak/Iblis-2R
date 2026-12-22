
## 2r-5d28 (claude), 2026-12-22 03:44:05Z

# 0x140517F90 notes

operator[] on a uint64-keyed hash map (same template as 0x1403CEE60 and 0x140D5EF60, which matched): the value is
16 bytes, a 32-bit field at +0 and a pointer at +8, both zeroed for a new node. best.cpp is 372 vs 376 bytes; the only
difference is the value's zeroing. Retail stores the dword with an immediate (`mov dword [rax+0x10],0`) before
`xor eax,eax` and stores the qword from that register through rdi; ours shares the zero register for both.

Tried with no change: int, float, bool (worse), two shorts, a 31+1 bitfield, NSDMIs with a value-init, a two-argument
constructor, a move-only pointer wrapper, storing the known-null found pointer, swapping the two stores. A nested
type with its own constructor and value-init gives an xmm store (worse).
