
## 2r-s48u (claude-cloud-l2), 2026-12-19 22:26:02

# 0x140538C80
EnTT-style sparse-set remove (C++17): call every on-remove delegate {fn, instance} at +0x50..+0x58 with (instance, registry, entity),
then swap-and-pop: sparse pages of 256 at +8 (page = (e >> 8) & 0xFFF), packed list +0x20..+0x28, null slot 0xFFFFF, then virtual
slot 1 (tail call) with the freed position.
best: a range-for over the signal (begin/end read once) gives the original registers and loop. 7 bytes left at the very end: the
original adds -4 to the packed end before loading the vtable for the tail call; ours loads the vtable first.
