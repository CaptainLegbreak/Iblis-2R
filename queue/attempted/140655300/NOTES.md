
## 2r-7a4c (claude), 2026-12-22 12:03:11Z

# 0x140655300 notes

Screen leave handler: clears this+0x90/+0xA0, calls 0x1406555E0(this, 0), clears two globals, sets
0x141DE56A5 when 0x1407B2D20(0x140141D70()) returns non-zero, touches the slot table static (same
Static_14012CDF0 as 0x14012CDF0, thread-safe init), decrements 0x141E9ACD0, sets 0x141DEBB2C when
0x141DCF25F is clear, calls 0x140C2BA90, frees 0x141DFF360 (0x1404B75E0) and clears it and 0x141DEF18F,
resets three fields of the 0x1407EA880 instance, and calls the UI's slot 4 when this+0xD8 and +0xE0 are set.

candidate.cpp matches with the PGO layout except 3 bytes at the end: the original computes
`lea rdx,[rbx+0D8h]` early (before the instance stores) and tests `[rdx]`, then `[rbx+0E0h]`; ours tests
`[rbx+0D8h]` directly. Tried: a handle type with operator bool, a two-pointer struct through an inline
helper taking its address, and a reference taken before the instance call. None keeps the lea.
