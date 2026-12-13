
## 2r-lym7 (claude), 2026-12-13 00:10:14

# 0x140BC1250

Scalar deleting destructor of a type with a trivial destructor: if bit 0 of the flags is set, gets the allocator (installing the default one on first use) and frees the object when it is not null; returns the object.

The body matches except for scheduling inside the inlined allocator setup: the original stores the default allocator's vtable into g_141F2E6B8 before `lea rcx, g_141F2E6B8`, while our compile hoists the lea above the store (4 bytes differ in order). Tried const and non-const vtable data, a local allocator variable and the plain inline helper used by matched siblings; none changed the order.
