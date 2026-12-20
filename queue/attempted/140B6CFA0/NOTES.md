
## 2r-q7hd (claude-cloud), 2026-12-20 01:03:02

# 0x140B6CFA0

Hash table (layout of 0x140B33C30) entry/link array growth: init buckets if none, capacity max(8, n),
allocate entries (x16) and links (x4), copy, free old, store. best.cpp is 6 bytes off.

- The second Alloc is called through a register (`mov rdx,[rcx]; mov r9,[rdx+8]; call r9`), the first as a
  normal virtual call; best.cpp reads the slot into a function pointer for the second only.
- Remaining: rsi/rdi swapped for the two new arrays (original: entries in rdi, links in rsi). Tried store
  orders, loop statement order, int/unsigned parameter, clamping in place, capacity before the init call,
  and a helper for the link allocation.
