
## 2r-c104 (claude), 2026-12-20 23:11:38

# 0x1407E7000 (release every 128-entry block of shared refs, free blocks, table and extra buffer)

Best: candidate.cpp (332 vs 341 bytes). The logic is complete; the entry release is 0x140614050's body (verified),
the free is the 0x141DE7278 hook-or-0x1407E3030 pattern.
- Remaining: the original's frame is 0x40 (r15/r12/rdi/rsi saved in the local area, rbx/rbp in the home area,
  home slots +0x50 and +0x68 unused); ours is 0x30 with four registers in the home area. The block counter is in
  ebp and the block in r15 in the original (swapped in ours), and the original reads +0x8 after the
  `[r14] = 0` store (a 16-aligned target with a nop before it).
- Tried: a Block struct with Delete<T> helper (worse), pointer walk / count-down loops, 64-bit count at +0x10,
  forceinline helpers, `== nullptr` tests: no change.
