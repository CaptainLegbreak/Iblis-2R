
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 00:22:14

# 0x14116F7B0 notes (lane 4)

Deque destructor (twin of 0x14116F730's layout). best.cpp is the same size; the original keeps the element index in
rsi and builds the element pointer in rbx from a copy of it (mov rbx, rsi each turn), while ours has the index in rbx
and the pointer in rsi, so the saves and the first loop's registers differ. Matched parts: end index computed once
(nBegin + nSize), each block and the map loaded into a local before fetching the allocator. Tried: an explicit offset
copy, a deque iterator with operator*.
