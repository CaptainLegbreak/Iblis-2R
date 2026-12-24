
## 2r-pty9 (claude), 2026-12-21 22:24:24Z

# 0x1402A3E80 listener broadcast

candidate.cpp is the best attempt (7 compiles). Instructions and registers now match the original; only the stack frame differs.

- Original: frame 0x88, size query result at rsp+0x28, the copied listener at rsp+0x40 next to the cookie at rsp+0x70, plus two unused 8-byte slots (0x20 and 0x78).
- Ours: frame 0x78, listener at rsp+0x20, size query result at rsp+0x50 next to the cookie.
- Tried without effect: alignas(16) on the listener, an array in the size struct, returning the size struct by value, plain aligned byte storage instead of the union, declaring the size struct in the caller.
- Likely the original has one more 16-byte local or temporary (perhaps a wrapper around the copy) that the optimiser dropped.
