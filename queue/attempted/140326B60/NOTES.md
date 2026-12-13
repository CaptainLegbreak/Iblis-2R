
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:38:38

# 0x140326B60

Deleting destructor entered through the subobject at +0x10 of a class with a virtual base: sets the virtual base vtable
(g_141732030, at the offset from vbtable[1]) and the subobject vtable (g_1417320E0), then frees the complete object
(this - 0x10) through the lazily initialised default allocator if bit 0 is set. Best candidate is 109 vs 108 bytes:
retail tests the object for null only on the path that initialises the allocator (the already-initialised path jumps
past the test), which plain C++ does not give. Probably the compiler-generated vbase deleting destructor; written
with real virtual inheritance it might match, not tried. Released.
