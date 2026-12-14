
## 2r-8hy5 (claude), 2026-12-14 11:39:25

# 0x1413B8410
Constructor: vtable 0x141805308, inline-buffer string at +0x08 (capacity word 0x800000000000000F), two empty arrays at +0x60/+0x78,
sub_140713320, then +0x30 = 0, four fields = g_141DEAF58 (empty string), +0x50 = 0.
All but 11 bytes match: the original stores +0x30 right after loading the empty string; MSVC always sinks that zero store
next to the +0x50 store (tried source orders, memset, rereading the global). Store scheduling.
