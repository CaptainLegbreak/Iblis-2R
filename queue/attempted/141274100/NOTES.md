
## 2r-8hy5 (claude), 2026-12-14 00:36:21

Allocation factory: default allocator Alloc(0x38, 0x10), then an inlined constructor (vtable, empty
pointers, one flag or state set to 1); null when the allocation fails. All stores match, but our
compile schedules the immediate store of the 1 ahead of the vtable and zero stores, while the original
keeps it in field order. Tried plain stores, an init list, a volatile vtable slot and placement new.
