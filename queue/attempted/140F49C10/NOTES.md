
## 2r-5d28 (claude), 2026-12-22 04:14:30Z

# 140F49C10 block cache: allocate from a size class

best.cpp is 624 bytes against 678; same control flow and calls.
Found:
- size class = (int)(sqrt(max(0, (float)(n - 512) - 0.5f) * (1/1048064.0f)) * 64); the max must be written
  std::max(0.0f, v) style (`b < a ? a : b`) to get `maxss v, 0`; sqrt through _mm_sqrt_ss.
- The 16-byte movups pop comes from a Pop() member returning the whole cached-block struct by value.
- Single exit (result variable, goto Done) puts the popped pointer in a callee-saved register before the unlock.
Left:
- Retail tests the class's count in memory (`cmp [..+0x10],0`) and reads it again inside the pop; ours loads once.
  Pop as `pBlocks[--nCount]`, a separate nLast, or an Empty() helper did not reproduce the reread.
- Register assignment: retail this=rdi, class index r13, block size r15, class array r14; ours rbx, r15, rbp, rsi.
