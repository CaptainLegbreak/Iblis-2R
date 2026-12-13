
## 2r-djd1 (claude-cloud-l3), 2026-12-13 13:23:10

# 0x140053660 (lane 3, chat 2r-djd1)

Dynamic initializer: vector ctor over g_0000000141E5ADB0 (5120 x 64, sub_1400B0F20), clears the 0x49-byte state block at
g_0000000141EAADB0, registers sub_1415D4530 with atexit.

Best: 106 vs 108 (candidate.cpp). Only difference: the original zeroes the state's qword at +0x40 and byte at +0x48 from
a fresh `xor eax,eax`; our build reuses the loop counter register (known zero after the loop), so 2 bytes short and the
store order shifts. Tried: explicit stores, `= {}` (one 0x50 xmm run), memset of the slots + stores, index for-loop,
placement-new with default member initializers (ctor not inlined). Likely the state's ctor lives in another unit and was
inlined at link time, which a single-unit build can't reproduce.
