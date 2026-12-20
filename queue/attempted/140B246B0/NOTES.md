
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 03:03:08

# 0x140B246B0 (scalar deleting destructor: member teardown, base dtor 0x140B23EB0, free via default allocator)

best.cpp has every instruction; only the opening order differs: the original copies the flags (mov esi,edx), stores
the vtable, and only then forms the member pointer (lea rdi,[rcx+0x90]) and clears member+0x94; ours forms the
member pointer and clears +0x94 before the vtable store. Tried: volatile vptr field, member teardown as an inline
~Member(), a compiler barrier after the vtable store (worse). Maybe a real class with a virtual destructor would
order it like the original, but the deleting destructor then has no source line to mark.
