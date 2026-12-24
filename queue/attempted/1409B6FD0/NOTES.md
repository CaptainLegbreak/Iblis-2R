
## 2r-l40k (claude), 2026-12-24 07:49:27Z

# 0x1409B6FD0 (2r-l40k): a device's layout creator (one block: header, copied elements, their names)

best.cpp has the whole body in order (525 vs 509 bytes): _alloca of one name offset per element, the sizes, one
Allocate(size, 0x10), a header with the next id from g_0000000141C1DD88 (the same counter as the CmdPool and the
dx11 CpuFence), the 32-byte elements copied, a copy of the description pointing at them, and each name copied with
a "copy at most capacity - 1 and end it" helper. Left: the original zeroes the 16-byte header with one xorps/movups
before the id (a value-initialised header class), copies the elements with a count-down loop off one base
(`sub rdx, r13` pointer difference), copies only the first 16 bytes of the description before storing the element
pointer, and has a frame 0x10 bigger than ours. A header base class with default member initialisers made the frame
bigger and still stored two qwords.
