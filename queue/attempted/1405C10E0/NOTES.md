
## 2r-c104 (claude), 2026-12-20 13:00:19

# 0x1405C10E0 (move an array of 16-byte elements into an already set-up array; allocator object 0x141D0CEA0, alignment 4, no call for 0 bytes)

Same family as 0x1406D59D0 (its best.cpp is the base here). Logic matches; registers do not: the original keeps
pOther in rbx from entry (both branches), this in rsi, mask in r14, saves rbx/rsi by mov and pushes r14; in the copy
branch it reads pOther->nSize and pOther->pData before this->capacity. Tried passing (first, first+size), passing
the array itself to Assign, the clear order of the steal branch.
