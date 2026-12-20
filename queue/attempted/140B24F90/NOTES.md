
## 2r-q7hd (claude-cloud), 2026-12-20 00:30:27

# 0x140B24F90 notes (lane 2r-q7hd)

Resize of a byte array {allocator interface, data, u32 size, u32 capacity}: shrinking only stores the size; growing
reserves max(cap + cap/2, new size, 8) through the allocator (slot 1 Allocate(n, 1), slot 4 Free), copies the old
bytes (size widened to 64 bits for the memcpy test) and value-initialises the new bytes (`new (&p[i]) unsigned
char()` keeps the original's per-iteration zero register). candidate.cpp is the same size and blocks; left: the
original computes the new capacity in ecx and copies it to ebp, and keeps the new block in rsi; ours computes in esi
and keeps the block in rbp. Tried an inline growth helper returning the capacity, template max, if/else forms.
