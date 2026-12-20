
## 2r-c104 (claude), 2026-12-20 12:59:36

# 0x1406AC890 (move an array of 32-byte elements into an already set-up array; process allocator 0x140BB4BD0)

Same family as 0x1406D59D0 / 0x14008ACC0 / 0x14143BAB0 (see their NOTES and docs/notes/claude.md). candidate.cpp
uses the Assign(this, first, last) helper; elements are moved (p10 cleared in the source). Logic and
instruction count match; the registers do not: the original materialises a zero in rbp at entry (used for the
compare, the steal branch clears and the element moves) and saves rbp/rsi/r15 by push (this in rsi, mask in r15),
ours pushes rbx/rdi/r14. Tried: signed compare of the capacity word, if/else instead of return, a move
constructor with placement new for the element copy.
