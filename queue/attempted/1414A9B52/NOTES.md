
## 2r-7a4c (claude), 2026-12-12 06:23:01

# 0x1414A9B52

Unaligned helper (no unwind entry) that runs `xgetbv` on the register number in ecx and stores eax and edx
separately to the two dwords at the second argument. The `_xgetbv` intrinsic returns one 64-bit value, so C++ joins
and splits it again (25 bytes). This looks like a hand-written assembly helper, not game source.
