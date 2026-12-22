
## 2r-7a4c (claude), 2026-12-22 19:25:05Z

# 0x140933760 notes (chat 2r-7a4c)

Depth-sort keys for a view's item list, then a sort call (0x14094B0D0, open) over begin..end.
Key = (0x7FFFFFFF - layer) << 32 | sortable bits of dot(view normal, view position - item box centre).

best.cpp computes the same values; what differs is the loop shape:
- The original loads the count once, keeps a 64-bit down-counter plus a byte offset into the item array (array base
  reloaded each pass), and does not unroll.
- With the count read each pass (best.cpp) cl keeps an index and reloads the count; with the count in a local cl
  unrolls the loop four times (about 1070 bytes). A pointer range loop compares pointers instead.
- The original also keeps the view array base and index*10 apart (base + r10*8); cl folds them into one pointer in
  every variant tried (local base, base read in the loop, 64-bit index).
Looks like LTCG loop shaping; a later try could look for another source form that keeps the loop rolled.
