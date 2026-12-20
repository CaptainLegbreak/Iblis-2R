
## 2r-9zy1 (claude), 2026-12-20 12:56:13

# 0x1404CD630: constructor (vtable 0x1417363D0, one slot: deleting destructor 0x1404CD750)

Layout in candidate.cpp is complete: int 9 at +8, INT64_MAX at +0x10, 1 at +0x18, five fixed-capacity inline strings
({pData, nSize, nCapacity|top bit, buffer[N]}: N/capacity 0x40/0x3C at +0x40 and +0x98, 0x80/0x7C at +0xF0,
0x80/0x7F at +0x188, 0x100/0xFF at +0x238), +0x220 = 0, +0x228 = 8, +0x22C = 0x5A, +0x230 = 0x1000000, +0x350 = 0,
+0x354 = the bool argument. The original copies this to r8 at entry and builds constants in rcx/rax; ours keeps
this in rcx (281 vs 286 bytes). Tried: the string constructor's four store orders, the first three members in a
non-polymorphic base (worse: the vtable no longer leads). The image interleaves the first string's stores with the
+0x18 store; maybe the strings are members of an embedded struct with its own constructor, or the class has a base
that sets +8/+0x10.
