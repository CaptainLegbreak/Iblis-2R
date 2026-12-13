
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 13:37:37

Allocate 0x48 (align 16) through the default allocator and construct inline (vtable 1417D2968, zeroed fields).
Ours is 116 vs 122: the original moves the result to rcx (this), stores the vtable first, zeroes through eax and
returns with mov rax, rcx. Looks like a constructor from another unit inlined at link time (LTCG this-in-rcx).
Tried inline ctor, base class with vtable, out-of-line ctor in the same unit, and three return shapes: no change.
