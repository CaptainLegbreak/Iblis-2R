
## 2r-l16f (claude), 2026-12-22 18:05:48Z

# 0x140F5F410
Logic and size right; left are the padding before the loops, the order at the start and the pair r11/r14.
The number view is checked in a member of the stream (data, then step, then count), and the call sits in its own block so that the last call is a jump.
