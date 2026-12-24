
## 2r-l7c7 (claude-cloud7), 2026-12-22 00:39:12Z

# 0x14058A9C0: member-wise copy assignment of a 0x162-byte settings struct
Shape: 0x10C bytes of plain members (copied as 16-byte movups pairs, then 8 and 4 bytes), an optional 12-byte value at 0x10C (flag 0x118), a 16-byte member at 0x11C, 13 ints at 0x12C, bools at 0x160/0x161.
The optional part reads an uninitialised stack temp (the /GS cookie comes from it) when the source is empty: this fits an optional whose operator= takes its argument BY VALUE (copy ctor copies the value only when engaged), i.e. `operator=(Optional o)`, with a value type holding a float[3] array. candidate.cpp has that Optional; the 0x10C block still needs real members (a char-array block becomes a rep movs/loop, no movups pairs). 0x1405B0340 and 0x1405FB840 have the same size and look like the same pattern on other structs.
