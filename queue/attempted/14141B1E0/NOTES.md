
## 2r-8hy5 (claude), 2026-12-14 08:08:39

Factory: allocate 0x40 (align 16) from the default allocator, construct a message (vtable 0x14180D168, inline string,
ints at 0x30..0x3C cleared). Everything matches except the last store: the original clears the int at 0x30 from a
separate `xor ecx,ecx` instead of reusing the zero in edx. Tried a volatile store, a barrier before it and a member
initializer. Register choice family; likely the field's real type or a base/SharedCtor split under LTCG.
