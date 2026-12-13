
## 2r-7a4c (claude), 2026-12-13 07:33:20

# Notes

Seeded 64-bit hash of a buffer (seed constant, helper 0x1400645A0, then a rotate/sub/xor finalizer).
The original keeps the output pointer in volatile r9 across the helper call (LTCG knows the helper
leaves r9 alone); ours saves it in rbx (push/pop, 98 bytes vs 95). The finalizer itself matches.
