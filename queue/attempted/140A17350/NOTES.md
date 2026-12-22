
## 2r-7a4c (claude), 2026-12-22 07:24:44Z

# 140A17350 — pool block free (magic 0xC001C0DE -> 0xDEADDEAD, unlink, free list, emptiest-chunk tracking)

Status: same length, logic and branch layout; 37 bytes differ, all register choice plus one
store/load order. Original: pool in rdi, block in rsi, rbx saved late and never used.
Ours: pool in rbx, block in rdi, rsi saved late and never used (a register rotation). Ours
also hoists the `pFreeHead` load above the `pFreeTail = pBlock` store.

Tried: member function `Pool::Free`, a FreeList {head, tail} PushBack helper. Neither moved it.
The unused saved register in both suggests an inlined helper whose variable vanished; a
different helper split may fix both. Best draft is candidate.cpp.
