
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 13:58:56

# 0x1404CAB30 (lane 2r-l4k9)
Inline 1 KB string built from a view: String_140035890 {pData,nSize,nCapacity} + char[0x400]; sets SSO defaults, cap |= 0x3FF, sub_14005CEC0 reserve, memcpy, terminate.
Best source-accurate form: best.cpp (114 vs 125). MSVC merges the 0x800000000000000F store with the |= 0x3FF into one store.
Original keeps both stores (r8 kept, byte [rax]=0 between, view loads before the second store).
Tried: barrier after byte store (43 bytes differ), local capacity + barrier (131), inline init helper (131),
volatile byte store (125 bytes, 36 differ: becomes or [mem] instead of or r8 + store; volatile not source-accurate anyway).
Likely the original came from a templated small-string base ctor in another unit; worth a look once that header exists in the tree.
