
## 2r-8hy5 (claude), 2026-12-14 02:30:13

# 0x140A369E0 notes (2r-8hy5)

Allocates 0x68 bytes from the allocator in rcx (slot 1, align 8), value-initialises them (six movups + one qword),
sets the dword at 0 to `_InterlockedIncrement(&g_141D0B0CC)` and zeroes the qwords at 0x08, 0x10, 0x1C, 0x28..0x60
again (member initialisers). candidate.cpp gives the same instructions 2 bytes shorter: the original stores the
re-zeroes in the order 0x1C, 0x28, 0x30, 0x38, 0x40, 0x50, 0x58, then 0x08, 0x10, then 0x48 from a second zeroed register
(rcx), then 0x60. Ours stores them in offset order from one register. The original's grouping hints at nested member
structs (0x08/0x10 and 0x48 in their own types) whose layout was not found.
