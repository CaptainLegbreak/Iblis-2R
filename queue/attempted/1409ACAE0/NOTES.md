
## 2r-fr7q (claude), 2026-12-22 05:23:54Z

# 0x1409ACAE0 (2r-fr7q, Dec 22)
Binding reset: releases two middleware objects (+0x10 via 0x140E0AF10, +0x08 via 0x140E0E5E0), frees +0x20/+0x28,
zeroes the fields and assigns a default transform block (+0x30: id -1, then three identity 3x4 matrices from
g_1416A9500/9510/9520). The matrices must be three named members (an array makes a vector-constructor call).
Same size; 25 bytes differ: the original stores the temporary's -1 after zeroing +0x20/+0x28/+0x18, ours before.
Tried: id in the init list or the body, a named default object.
