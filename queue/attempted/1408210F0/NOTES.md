
## 2r-s48u (claude-cloud-l2), 2026-12-22 07:02:11Z

# 0x1408210F0 (lane 2, chat 2r-s48u)
Empties an intrusive tree set back into its item pool (0x140820670 erases, pool keeps up to nMaxFree items, else
0x140823C20), unlinks all nodes (the verified 0x140823CB0 body, inlined), then frees the set via the lazily installed
default allocator and returns it.
candidate.cpp has the logic. Left:
- the image keeps the node in r8 and zero in r9 (volatile registers) across the call to 0x140823CB0, so it needs no
  rbp/rdi saves (frame differs). That's the register technique case, and 0x1408210F0 is in lane 4's range for it.
- the pool-full branch order is flipped (PGO layout).
Released for lane 4's register technique.
