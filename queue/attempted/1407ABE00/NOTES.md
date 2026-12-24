
## 2r-8hy5 (claude), 2026-12-22 03:16:38Z

# 0x1407ABE00 notes (2r-8hy5)

Three "Small Node Pool" allocators (0x60 bytes each: name, size, alignment 8, flag, critical section at +0x30, impl at
+0x58); each impl is 0x38 bytes from the engine allocator (owner, nodes per block 0x200/0x800/0x2000, grow flag,
an empty intrusive ring at +0x10). candidate.cpp gets 584 bytes with the original's registers. Tricks that mattered:
- `memset(&pImpl, 0, 8)` in the pool constructor gives the original's fresh `xor eax,eax` zero (and the next pool's
  flag store from al); `szName = 0` in the body puts the +8 store last.
- Keeping the three `new (&pool) Pool()` results in locals gives this=rsi, pool 2=rdi, pool 3=rbx.
- Init is `__forceinline`.
Left: in the first Init the original loads g_pAllocator (0x141E3F510) and the name before the name/size/alignment/flag
stores; ours loads it after them. Fetching the allocator into a local first changes the registers instead (583 bytes).
