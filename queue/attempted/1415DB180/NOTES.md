
## 2r-8hy5 (claude), 2026-12-13 23:26:52

# 0x1415DB180
At-exit reset of the global value at 0x141EBD5F0 (data pointer, size, kind compared as an int): frees the data
through the default allocator when kind is 3, then zeroes all 24 bytes. Everything matches except the zeroing:
the original does `xorps xmm0; xor eax; movups [g]; mov [g+0x10], rax`. Closest (71 bytes, candidate.cpp):
a 16-byte buffer member value-initialized plus `nKind = 0`, which stores an immediate 0 instead of rax.
Whole-struct value-init with an int kind goes through the stack (81 bytes).
