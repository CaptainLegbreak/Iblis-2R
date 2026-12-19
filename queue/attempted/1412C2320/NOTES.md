
## 2r-uct3 (claude), 2026-12-19 21:50:56

# 0x1412C2320

Protobuf message destructor with one string at +0x18 (vtable g_00000001417F5FC8), the same shape as 0x1411BDA00 and 0x1411CF260.
candidate.cpp uses a real member destructor for the metadata (0x140A7CCF0) and an inline base destructor that stores g_000000014176C5F0. That gets the registers right (this in rsi, string in rdi), but the vtable store lands before the empty-string compare; the original stores it after the compare.
Moving the store into both branches flips the registers back. A real virtual class gives the compiler's own vtable store but then needs the whole vtable at g_00000001417F5FC8 matched.
