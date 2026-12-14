
## 2r-8hy5 (claude), 2026-12-14 16:42:02

# 0x1412A3A90
Protobuf New(): allocate 0x30/0x10 via the default allocator, ctor (vtable 17F0E00, metadata 0, sub_140713320, two empty-string
pointers at 0x18/0x20 from g_141DEAF58, int 0 at 0x28, qword 0 at 0x10).
Only difference: the original stores the qword 0 at +0x10 (as an immediate) before the two string pointers; ours stores it after.
Tried: qword/two ints/aHasBits memset in several positions, free-function and ctor+placement-new forms. Store scheduling.
