
## 2r-8hy5 (claude), 2026-12-21 03:37:17Z

# 1407FF4A0 — append a list of jobs to a locked job queue

Best: candidate.cpp, 176 vs 177 bytes. Loop (pointer walk with 64-bit down-counter from a 32-bit count), the
reload after the lock inc, the `pFirst ? pFirst : pJob` cmov, the volatile head read (mov+test) and the
`if (!pHead)` order all match. Left: register roles. Original: queue r14, count ebp, last rdi, first rsi, and it
saves rbx without using it (a variable eliminated late, maybe an index). Ours: queue rbp, count esi, last rbx,
first rdi. Tried all 6 local declaration orders, indexed loops (32/64-bit), end-pointer loop.
