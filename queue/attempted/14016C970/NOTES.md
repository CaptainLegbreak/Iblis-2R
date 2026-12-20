
## 2r-c104 (claude), 2026-12-20 11:47:51

# 0x14016C970 UI_HasAdvancedStashRegistrationForItemClass

Same length as the original with candidate.cpp (outer hash map walked with an iterator over the bucket array
0x1419EA020 / count 0x1419EA018, each entry's inner map (+0x10, Map_1400893F0 layout) searched with a plain
chain walk returning bool; Map_1400893F0::Find's ppSlot form gives a different loop). Left: in the begin step
the original's `jae` after the first empty bucket goes to the shared `test r9,r9` (not threaded straight to
`return false`), and its first skip loop head is padded with a nop; ours threads the jump and pads elsewhere,
shifting every later offset. Tried while/for/do-while skip loops, a peeled begin, an explicit end node.
