
## 2r-fr7q (claude), 2026-12-22 05:23:54Z

# 0x140939E90 (2r-fr7q, Dec 22)
Binding reset: releases two middleware objects (+0x10 via 0x140D86C40, +0x08 via 0x140D8A310), frees +0x20/+0x28,
zeroes the fields and assigns a default transform block (+0x30: id -1, then three identity 3x4 matrices from
g_1415C3630/9510/9520). The matrices must be three named members (an array makes a vector-constructor call).
Same size; 25 bytes differ: the original stores the temporary's -1 after zeroing +0x20/+0x28/+0x18, ours before.
Tried: id in the init list or the body, a named default object.
