
## 2r-38pl (claude-cloud), 2026-12-14 14:54:46

# 0x140B302D0

- Same reserve as 0x140B1BA90 (see its notes) for 16-byte entries with alignment 1: new = max(max(cap + cap/2,
  nNeeded), 8), Allocate(new*16, 1), memcpy nSize*16, Free old, store data and capacity.
- Same blocker: the original computes the capacity in r8d and copies it to esi just before Allocate, with the block in
  rdi; our forms keep the capacity in edi and the block in rsi (and here even spill nNeeded to edi). Whoever cracks one
  of the two gets the other.
