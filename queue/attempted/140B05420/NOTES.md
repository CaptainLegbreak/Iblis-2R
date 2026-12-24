
## 2r-uct3 (claude), 2026-12-19 20:51:28

# 0x140B05420

Clears +0xA0..+0xB0, then if more than the kept count is pending calls the flush callback (+0x30, user +0x40): -1 gives 2, 1 or 2 pass through, others give 1, 0 resets the pending fields; a missing callback gives 2. Always sets +0x1B8 = 1.
2 bytes longer than the original: our result lives in ecx because rax holds the callback; the original loads the callback into r9 and keeps the result in eax. Tried a pointer local, a switch, an inline helper.
