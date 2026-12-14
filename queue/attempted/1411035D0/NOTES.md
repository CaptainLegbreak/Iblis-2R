
## 2r-8hy5 (claude), 2026-12-14 14:39:45

1411035D0: proto mutable getter (has-bit 4, field 0x28, 0x20-byte value with vtable g_1417CEAF0). Logic matches; the original zeroes the value's fields with immediate stores (no zero register) and duplicates the epilogue on the null path. Tried init-list, ctor body, metadata member, volatile fields, explicit null check and placement-new forms; MSVC always shares a zero register. Looks like late (LTCG) inlining of the constructor.
