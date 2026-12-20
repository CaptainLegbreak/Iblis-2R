
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 01:48:27

# 0x140F0CDB0

Reset unless the vtable +0x28 check says locked: copies the default 24-byte block (aligned type, movaps), clears two ints in each 24-byte entry and the entry count, clears +0x58, destroys every 64-byte item through 0x140F0E210 (inline SetCount(0) on the item array at +0x60), then clears +0x68 and +0x20. best.cpp is 175 bytes with 6 bytes off.

What's left: in SetCount the original keeps the old count in eax and negates a copy in ecx. Ours does the reverse. The other fixes are already in: the item array as a struct with an inline SetCount (needed so the count load comes after the two stores), a local entry pointer in the clear loop, and a do-while over the old count. Tried for the swap: a separate old-count local, count minus new count, pointer and index loops (both longer).
