
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:38:47

# 0x1402E64B0 notes (2r-l4k9)

Calls 0x1407D0100, allocates 0x60 bytes (align 0x10) from the allocator object at 0x141D0B100, value-initialises a
0x60-byte object in it and stores the pointer at owner+0xA8. The original zero-fills (movups at 0,0x10,0x20,0x40,0x50)
and then stores the members again: qwords at 0x20 and 0x28 (rdx), movups at 0x30, dword at 0x40 (ecx), qwords at
0x48 and 0x50, i.e. `new (p) Data()` with members that have constructors.
Best (best.cpp, 96 B vs 102): two {ptr,ptr} members with constructors at 0x20 and 0x48, `void* aMiddle[2] = {}` and
`int nCount = 0`. Ours drops the store at +0x20 and uses one zero register; the original keeps it and uses edx for the
qword zeros and ecx for the dword. Tried init lists, ctor bodies, default member initialisers, a {int,ptr,ptr} tail.
