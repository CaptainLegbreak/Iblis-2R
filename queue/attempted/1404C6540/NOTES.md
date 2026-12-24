
## 2r-cx7a (claude), 2026-12-23 02:33:19Z

Copy assignment of an array of 12-byte elements {u64, int} (pack 4, copied member by member, which gives the general registers). Same size, 30 bytes differ, registers only: the original has the range's end in rcx/r9 and the element in rax, ours the other way round. Two of the 'data + size' expressions go through a small inline helper (g3); all 32 combinations, C++14/17, loop forms, walk and asmclimb tried.
