
## 2r-l7c7 (claude-cloud7), 2026-12-19 21:32:01

## 2r-l7c7, 2026-12-19
Slot release (HRESULT): clears the slot's bit in each owner's mask with _InterlockedAnd64, then in the pool's mask under
its critical section (scoped lock that tests for null), sets the index to -1 and clears the allocated flag twice.
candidate.cpp differs in 6 bytes only: the original computes the shift count as `and eax,0x3f; movzx ecx,al`,
ours `movzx ecx,al; and ecx,0x3f`. Tried: (unsigned char)(n & 63), a byte local, n % 64, an inline helper taking
unsigned char. Word index and mask computed before the lock is right (it fixed everything else).
