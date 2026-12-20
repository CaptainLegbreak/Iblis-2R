
## 2r-9zy1 (claude), 2026-12-20 13:08:44

# 0x14057F4B0: array move-assignment (20-byte entries; the array family of 0x14143BAB0, 0x1406AC890, 0x1405C10E0)

candidate.cpp is the right size (296) and every instruction but the register names: this lives in rdi where the
original has rsi (and the end pointer in rsi where it has rdi), and the copy loop's destination in rcx where it has
rax. What got it to that point: void return; the not-owned flag as a bitfield after a 63-bit capacity; in the
take-over branch read pOther->pData before clearing our flag; Assign(first, last) with the count as last - first
(the /20 by multiply); after reallocating set the flag to 0 before the capacity (one masked whole-word store);
C++17 (the allocator slot is loaded into r9 before the call). Tried for the permutation: the loop increments either
way, placement new, the range computed in the caller. Same residue as the rest of the family (docs/notes/claude.md).
