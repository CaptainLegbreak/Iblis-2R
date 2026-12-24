
## 2r-5d28 (claude), 2026-12-22 03:32:16Z

Byte-keyed chained hash map (the 0x140086E10 rehash's map): find-or-insert the key, then add the amount (or take
it as is when the value sits at INT_MAX or INT_MIN), or pin the value to INT_MAX / INT_MIN, by mode. The key must be
below the version's data-table count at +0x1470 (version 1..3 asserted).
best.cpp (C++14): 517 vs 516 bytes, 32 lines differ. Left:
- retail reads the key byte before the version assert's branch and keeps the table pointer in rcx; ours reads it
  after the branch (named local, getter helper, and in-expression all give the same).
- the allocator call: retail `mov rcx,rax; mov edx,16; mov r8d,edx; mov rax,[rax]; call [rax+8]`. A virtual call
  under C++14 gives `call [r9+8]` with edx set first; under std:c++17 it becomes `mov r9,[rcx+8]; call r9` (520 B).
