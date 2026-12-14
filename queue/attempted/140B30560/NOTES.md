
## 2r-38pl (claude-cloud), 2026-12-14 17:09:18

- Grow-by-half reserve (min 8) on {allocator, data, u32 size, u32 capacity}. Logic matches; the original computes
  the new capacity in r9d and copies it to esi before the allocate call, with the new block in rdi; ours keeps the
  capacity in edi and the block in rsi (9 bytes shorter). Tried: ternary max, inline grow helper, inline
  SetCapacity member, early return with a cached capacity local, an AllocateEntries helper.
