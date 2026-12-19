
## 2r-l7c7 (claude-cloud7), 2026-12-19 21:19:32

## 2r-l7c7, 2026-12-19
Appends a default protobuf message (vtbl g_1417D2E00, 0x28 bytes) to a bc::vector held by value, growing by half.
candidate.cpp is 406 of 408 bytes with the same flow: capacity read twice in the growth formula (gives the
shr-then-mask), __forceinline copy/destroy range helpers (hoisted ends), allocator slot read into a local (lessons),
virtual deleting dtor through slot 0 with flags 0, Free through slot 0x20.
Left: (1) the capacity bitfield store xors with the new value first in the original (`mov rax,rbx; xor rax,r9`);
(2) the appended element's stores: the original writes the vtable, +8, +0x10, then `lea rax` and +0x18/+0x20;
ours writes +8 first and keeps the indexed form; (3) one lea order in the copy loop. A body-written default ctor and
a slot pointer did not change (2).
