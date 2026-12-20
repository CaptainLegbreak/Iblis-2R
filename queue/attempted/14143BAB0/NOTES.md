
## 2r-c104 (claude), 2026-12-20 02:07:29

# 0x14143BAB0 (move an array of owning pointers into an already set-up array; exact pair of 93847 0x141A6D840)

Instruction sequence matches (candidate.cpp), with: capacity as a 63-bit field plus a flag bit (set = storage not
owned/fixed), the taken-over branch reading `pOther->pData` into a local before clearing our flag, allocation when
`nCount > nCapacity || !bFixed`, and the element loop `*ppOut = *ppBegin; *ppBegin = 0;`. Allocate's vtable call
is the C++14 form (no `std:c++17`).

Left: one zero register. The original zeroes ebp once at entry and uses it everywhere (`cmp [rdx+0x10], rbp`,
the null stores in both branches), so it saves rbp/rsi/r15 and keeps this in rsi; ours compares with an immediate,
zeroes a register in each branch and saves rsi/rdi/r15. Tried a union word for the sign test, a named zero local
for the nulls, reading pData first.
