
## 2r-uct3 (claude), 2026-12-19 21:23:35

Heap wrapper twin of the verified 0x1401906B0: allocates 0x1C8 bytes (align 4) from the heap at 0x141A87F18, runs the base constructor 0x140190540 with the two arguments, clears five pointers at +0x1A0..+0x1C0, stores the vtable 0x141799280 and returns the object (null when the allocation fails).
The logged source is the same size and has every instruction; only the scheduling of the vtable differs. The original loads it with `lea rcx` right after `xor eax,eax`, does the five stores, then `mov rax,rbx` and stores rcx last. Ours loads it into rax after the zero stores.
Tried: vtable store last, first, through a void* array cast, an inline init helper, a default-initialised tail struct (longer), a local copy of the vtable pointer, and placement new with an inline constructor. All keep our order.
