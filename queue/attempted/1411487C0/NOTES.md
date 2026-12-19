
## 2r-uct3 (claude), 2026-12-19 20:43:01

# 0x1411487C0

make_shared of an empty string: 0x38-byte block (uses/weaks = 1, vtable g_1417C5C08, inline 15-char string) from the default allocator; result = {&block->value, block}.
Our build keeps 0x10 in a callee-saved register and zeroes with a register; the original uses immediates and computes block+0x10 even when the allocation failed. Same zero-store issue as 141236150.
