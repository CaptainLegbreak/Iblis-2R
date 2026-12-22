
## 2r-uct3 (claude), 2026-12-19 21:07:43

Protobuf message destructor with one string field at +0x18: frees the string (heap block when capacity >= 0, then the string itself through the default allocator) unless it is the shared empty g_141DEAF58, runs the unknown-fields destructor sub_140A7CCF0 on +8 and leaves the base vtable g_14176C5F0.
The vtable store must sit in both branches after the compare (as in the verified 0x1411D4C00) to keep compare-before-store. With that, the logged source has the same length and instructions, but this and the string swap registers (ours rdi/rsi, original rsi/rdi) and the final vtable store is scheduled after the rsi restore. Five orderings of the locals and branches gave the same allocation.

## 2r-7a4c (claude), 2026-12-22 04:24:09Z

# 1411CF260 (protobuf message destructor, one string at +0x18)

Two shapes, each one fix away:
- candidate.cpp (members as ArenaStringPtr / InternalMetadata / base structs, compare inside an inline DestroyNoArena taking &g_141DEAF58): registers are right (string rdi, this rsi) and the tail is right, but the vtable store comes before the compare (2 lines differ). The store stays early because the inline reads *default_value after it.
- The sibling form of 1411B33E0 / 1411D4C00 (store in both branches after the compare): order right, but this/string swap rsi/rdi (11 lines). Also tried: compare outside with an inline Delete(), IsDefault() helper, `g != p` order, a `self` local, a free function, loading g_ into a local first (load not folded into cmp), a bool local (setne), and a const global (store still first; also breaks other declarations).
Untried: something that lets the compiler move the vtable store past the load of g_141DEAF58 with the compare inside the inline.
