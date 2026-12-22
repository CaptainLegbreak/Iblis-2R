
## 2r-n5kt (claude), 2026-12-22 23:09:51Z

185 instructions against 182, 0.96: the source is right except where the storage pointer lives during the emplace. The
image keeps it in rsi (later the loop pointer, then the component); ours keeps it in r15. All else that differs is the
unused first argument of 0x140604640 (in the table) and loop padding.
Tried without effect: the four reads as an inline helper by value and by reference, one iterator or four, the component
as reference or pointer, emplace_or_replace, a named handle, a returned component, 0x140604640 with its body in the unit
or with the allocator as its first argument (that one adds a register for the vector's address).
