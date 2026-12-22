
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 02:26:42Z

# 0x1402EC290 (lane 4, 2r-l4k9)

blz::vector<int> open-gap (insert without values): returns {gap begin, end of the part still holding old elements, gap end}. Capacity is a 63-bit field with the not-owned flag on top, as in the verified 0x14006A1A0.

best.cpp has the same length and instruction sequence; what differs is register choice in the two in-place copy loops (source and destination swapped between rcx/rdx/r8) and nIndex+nCount computed from rbp (ours) instead of r9. Settled: the backward move with a destination pointer starting at the end, the allocator call through the function-pointer local, a copy helper returning the destination.
