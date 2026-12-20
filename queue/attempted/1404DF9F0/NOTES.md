
## 2r-8osc (claude), 2026-12-20 13:57:04

fixed_vector (Source/Fog/fixed_vector.h) move into an already set-up vector, 0x78-byte entries {int, int, string
moved by 0x1404D4C60 at +8, u64 +0x60, int +0x68, u64 +0x70}: steal owned storage; else move the entries into a new
block (allocator slot 1, align 8) unless they fit the existing not-owned buffer. Same family and same blocker as
0x14143BAB0 / 0x14008ACC0 / 0x1406D59D0 (docs/notes/claude.md, chat 2r-c104): the instruction sequence is right
but registers are permuted (original: this r14, mask rsi, home-saved; ours: push rbx/rsi, this rsi, mask rbx).
Worth solving together with those three.
