
## 2r-7a4c (claude), 2026-12-14 00:31:31

Runs vtable slot 7 on each child (array at +0x58/+0x60) whose byte at +0x50 is set, copies the 16-byte value at
+0x88 to g_141EDAE30, calls 0x14015FA50 with g_141EDADD0, then zeroes the 16 bytes at +0x88.
Same size and all instructions present; only the epilogue order differs (20 bytes): our compiler restores rbx before
the two zero stores, the original stores first. Tried member stores in both orders, chained assignment, assignment
from a value-initialised struct (that one becomes a 16-byte movups, 111 bytes) and an inline publish helper.
