
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 22:59:22

# 0x1413FE130 notes (lane 2r-l4k9)

make_shared from the default allocator: a 0x50-byte control block (vtable 0x1417320F0, uses and weaks 1) holding an object with vtable 0x141806500, an inline-buffer string and three zeroed ints; returns {object, block} through the hidden pointer.
best.cpp (167 bytes against 171) has the same stores; the original keeps the block in rcx and emits the stores nearly in source order (counts, vtables, string, then the ints), where ours is scheduled freely and keeps the block in rax. Tried a ref-count base class, union storage with placement new, and a class operator new.
