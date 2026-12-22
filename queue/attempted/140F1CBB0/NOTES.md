
## 2r-pty9 (claude), 2026-12-22 03:56:18Z

# 0x140F1CBB0 notes

Writes six corner values (from a 16-byte rectangle of u16s) per masked element into a strided stream; the
rectangle index is a float made finite and non-negative (and with inf, cmpneq, abs by shift pair) and clamped
to count-1. The unused 5th argument's slot holds the 0xFF default mask byte; the mask cursor is a ternary of two
constructed temporaries (gives retail's stack round trip). candidate.cpp is 333 vs 331: the output and mask
pointers swap r8/r9, and the clamp keeps the infinity constant in a copy (movaps xmm2,xmm0) instead of retail's
in-place andps on the loaded value. Swapping _mm_and_ps operands or computing abs first changed nothing.
