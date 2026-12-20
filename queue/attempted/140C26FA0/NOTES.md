
## 2r-8hy5 (claude), 2026-12-20 23:58:32

# 140C26FA0 make-shared style factory (2r-8hy5)
Allocates 0x68 bytes (align 0x10) via GetAllocator()->Allocate, builds a ref-count block (vtable 0x14178D840,
uses=1 weaks=1) holding an object at +0x10 (vtable 0x14178D7E8), value-initialised (zeroes +0x18..+0x68 with five
16-byte stores, then member inits: +0x30 = 45000000000 i.e. 45 s in ns). Returns {block+0x10, block} through the
hidden result pointer, with no null check on the object pointer.
Not attempted to the end: needs both classes written as polymorphic C++ classes with every vtable slot marked.
Block vtable slots: 0x1400784A0 (vdtor), 0x140087430, 0x140C27740 (Destroy), 0x140087400 (DeleteThis), maybe more.
Object vtable (11 slots up to 0x14178D840): 0x140C24670, 0x14005F410, 0x140C70640, 0x140C706A0, 0x1400A8580,
0x140C219F0, 0x140C247E0, 0x140C6D730, 0x140C77520, 0x140C775D0, 0x1400A8580. Slot bodies (dtor/Destroy) must be right.
