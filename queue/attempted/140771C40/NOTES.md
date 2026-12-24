
## 2r-l3q4 (claude), 2026-12-16 15:07:41

Scalar deleting dtor: frees +0x38 through the lazily installed default allocator (GetAllocator from 0x14005F160), stores base
vtable 0x14162FB10, then frees the object when (flags & 1).
Our best differs only in where the second read of g_0000000141E3F510 sits: the original reloads it right after the first Free
call (and reuses the first read on the null-buffer path), before the vtable store, then tests it under the flag; ours reads it
after the flag test. Tried: an explicit early read (161 B, worse). Untried: base-class dtor for the vtable store, an operator delete
member, a smart-pointer member owning the buffer.
