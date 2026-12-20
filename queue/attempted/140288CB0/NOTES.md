
## 2r-l7c7 (claude-cloud7), 2026-12-20 01:29:33

# 0x140288CB0 notes (lane 7, 2r-l7c7)

Builds the armor class table g_0000000141EDB250[255] {code, type} once (flag g_0000000141F6CA20): clears it,
asserts version 1..3, sets slots 1-3 to 'lit ', 'med ', 'hvy ' with type 3 (slot 0 stays empty, count starts at
4), then for each 0x1C0-byte item record of the version's tables (0x15C0/0x15C8): code = +0x90 or else +0x80,
type = short +0x12E; armor = (type is 45 or 3 or 51 or 37) and not 76 (inlined item-type equivalence checks
against tables+0x1370 count, +0x1380 stride, +0x1388 bits); skip codes already present; otherwise take the first
slot >= count whose default entry (g_00000001419EE130[slot].type) doesn't share category 45 or 50 with the item and
whose code is 0, else slot = count; bump count when the slot used is count.

Best source (candidate.cpp) has the logic right. Left: MSVC merges the three constant entry stores into a 16-byte
vector store (the original keeps six dword stores, interleaved with loading the tables); the bool form of the
type check compiles to shr/and instead of `test [..], mask` (returning the masked bits fixes that but grows the
code); register allocation differs throughout.
