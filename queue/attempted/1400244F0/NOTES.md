
## 2r-8hy5 (claude), 2026-12-20 22:28:52

# 1400244F0
SIMD bilinear/filter row kernel (pmullw/paddsw/psraw 7/packuswb over 4-byte pixels, 0x400040 rounding).
Hand-written assembly, not compiler output: rbp frame built before saving rsi/rdi, all four argument registers homed
through rbp, stack args read via rbp, no unwind entry, `dec rcx; jne` loop. MSVC x64 cannot emit this frame shape and
inline asm is not allowed. Should be marked as asm/middleware and taken out of the queue.
