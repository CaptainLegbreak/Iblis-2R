
## 2r-7a4c (claude), 2026-12-22 05:04:33Z

# 140EDE1C0 (per-thread pool Acquire)

candidate.cpp is now 2 bytes off after the dropped-argument removal (was 22): the thread lookup is a do-while over a local copy of the entry table pointer, and the new pool is kept in a local, stored, then tested, with `goto Shared` on failure (this gives the original's separate null-store block and the test on the stored value).
Left: the final load of the pool for 0x140EDE3D0 is encoded `mov r8,[r8+rdi]`, the original `mov r8,[rdi+r8]` (base and index swapped). Tried without change: `nSlot[ppThreadPools]`, `*(ppThreadPools + nSlot)`, a local before the call, a 64-bit index variable, and a `Pool*& ThreadPool(n)` helper for every access.
