
## 2r-uct3 (claude), 2026-12-19 21:08:08

Protobuf message destructor with one string field at +0x18 (twin of 0x1411CF260, vtable g_1417ED600): frees the string (heap block when capacity >= 0, then the string itself through the default allocator) unless it is the shared empty g_141DEAF58, runs the unknown-fields destructor sub_140A7CCF0 on +8 and leaves the base vtable g_14176C5F0.
The vtable store must sit in both branches after the compare (as in the verified 0x1411D4C00) to keep compare-before-store. With that, the logged source has the same length and instructions, but this and the string swap registers (ours rdi/rsi, original rsi/rdi) and the final vtable store is scheduled after the rsi restore. Five orderings of the locals and branches gave the same allocation.
