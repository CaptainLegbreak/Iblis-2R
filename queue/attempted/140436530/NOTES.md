
## 2r-l7c7 (claude-cloud7), 2026-12-13 10:29:18

# 0x140436530 (2r-l7c7)
NPC 408 scroll-text callback (record 27 states 0/1/13; quest 23 byte 0x34). candidate.cpp's body after the NPC test
is byte-identical; the difference is the class-id helper: retail materialises -1 for a null target and still does
`cmp ax, si` (212 bytes), ours threads the null case straight to the return (207). Tried a uint16 local + if and
a switch on it. Probably PGO keeping the cold path unthreaded.
