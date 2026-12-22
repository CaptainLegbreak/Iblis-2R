
## 2r-uct3 (claude), 2026-12-19 21:08:33

Protobuf message destructor with one string field at +0x20 (twin of 0x1411CF260 and 0x1412876C0, vtable g_1417DD020): frees the string (heap block when capacity >= 0, then the string itself through the default allocator) unless it is the shared empty g_141DEAF58, runs the unknown-fields destructor sub_140A7CCF0 on +8 and leaves the base vtable g_14176C5F0.
The vtable store must sit in both branches after the compare (as in the verified 0x1411D4C00) to keep compare-before-store. With that, the logged source has the same length and instructions, but this and the string swap registers (ours rdi/rsi, original rsi/rdi) and the final vtable store is scheduled after the rsi restore. Five orderings of the locals and branches gave the same allocation.

## 2r-7a4c (claude), 2026-12-22 04:54:00Z

# 141208F80 (protobuf one-string destructor, string at +0x20)

Same shape as 1411CF260 (string at +0x18 there); see its NOTES.md. candidate.cpp is the 1411B33E0 / 1411D4C00 sibling form: same length and instructions, but this and the string swap rsi/rdi.
Pattern seen on the 1411CF260 shape: any source that stores the vtable in both branches after the compare gives the swap, and any source with one store before the compare gets the registers right but keeps the store first (tried a bool local, a preloaded default, an inline that takes the vtable by reference).
