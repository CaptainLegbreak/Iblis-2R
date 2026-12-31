
## 2r-l41k (claude), 2026-12-31 01:38:13Z

# 0x140444380 (2r-l41k, Dec 31): places the object of a town's or a boss's exit up to three steps from a unit
Two instructions out of place: at the end of the loop the original reads both offsets again before it tests the result and jumps straight
back (je); ours tests first and reads them on the way back. All else is equal. What gave the rest: the room's coordinates struct is
0x20 bytes, copied by a null-testing getter with one empty loop (movd, psrldq); the class id getter returns unsigned (`mov r14d, -1`,
and with it the loop's alignment and all registers). About 60 loop forms tried (for, while, do, goto, the result in a struct or behind
a reference, the offsets in locals at either end, the step as an inline function).
