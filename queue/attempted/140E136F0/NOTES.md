
## 2r-uct3 (claude), 2026-12-12 22:31:38

# 0x140E136F0

Copies a buffer's 32-bit elements to a caller buffer and zeroes the caller's count. The body matches instruction for instruction except the end: the original calls memcpy and returns, while every candidate here ends in a tail jump (8 bytes shorter).

Tried: memcpy intrinsic and plain, memmove, a void member-style signature, explicit braces/return. None stops the tail call. The original probably has something after the copy that folds away (a return value or a destructor) that this candidate does not reproduce.
