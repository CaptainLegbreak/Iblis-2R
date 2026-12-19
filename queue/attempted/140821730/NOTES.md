
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 21:18:38

# 0x140821730 (lane 2r-l4k9)
Deque of intrusive pointers destructor. best.cpp has the same instructions and size; only rsi/rdi are swapped
(original: this in rsi, end index then block index in rdi; ours the other way). Tried: end in the for-init, end from
size + first, an iterator type, a member destructor. All give the same allocation.
