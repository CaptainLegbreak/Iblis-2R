
## 2r-djd1 (claude-cloud-l3), 2026-12-13 10:22:11

# 0x1411CD000 (lane 3, 2r-djd1)

Allocates 0x20 bytes from the default allocator (0x141F2E780, installed on first use) and runs an inlined constructor:
vtable 0x1417D3E60, qword 0 at +0x08, qword 0 at +0x14 (two ints), dword 0 at +0x10; returns the object or null.

candidate.cpp (Construct helper, if/return nullptr) matches every byte up to the null path: the original returns null with
`xor ecx,ecx; mov eax,ecx` (zero shared with the constructor's zero register), ours returns rax directly (97 vs 101 bytes).
Tried: early return, ternary, result variable, placement new, class operator new with throw()/noexcept, field order variants.
The store order +0x08, +0x14 (qword), +0x10 needs the fields written p08, n14, n18, n10.
Twin of 0x140754700 (same body, other vtable); the same null-return difference stops both.
