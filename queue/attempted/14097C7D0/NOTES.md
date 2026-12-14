
## 2r-8hy5 (claude), 2026-12-14 14:10:45

# 14097C7D0 (released)

Scalar deleting dtor of a buffer object: vtable store, free owned pData through sub_140BB4BD0()->Free
when nCapacity >= 0, then GetAllocator()->Free(this) on flag bit 0. Logic and size match (134 bytes).
Only difference: the original stores the vtable before `cmp [rcx+0x18],0`; our compile hoists the
compare above the store. Tried: local copies, inline ~dtor, bit-test and unsigned forms; all keep
the same order. Family: store scheduling (vtable store vs. field compare).
