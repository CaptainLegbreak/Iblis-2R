
## 2r-q7hd (claude-cloud), 2026-12-19 22:24:16

blz::vector shrink-to-fit, 0x1E8-byte elements (sibling of the verified grow 0x140D1B220 and mover 0x140D1B5C0).
2 bytes off: everything matches except the free branch builds the 0x8000000000000000 mask in rax where the
original uses rcx. Needed so far: capacity and size read into locals first (capacity first), allocation through
the vtable function pointer local, the pointer loaded before FOG_GetAllocator in the free branch.
Tried for the last register: &= vs = x & mask, clearing before/after the null store, a 63-bit bitfield clear in
a union, unsigned capacity, swapping the branches, a redundant capacity test around Free, C++17. None moved it.
7 functions in the image share the free branch's bytes (e.g. near 0x14024C235, 0x1402A3BF7, 0x1402D61F9,
0x14083E0B7); a match of any of them may show the form.
