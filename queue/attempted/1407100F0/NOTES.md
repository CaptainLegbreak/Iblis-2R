
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 19:02:55

# 0x1407100F0

std::vector<0x20-byte element>::_Change_array: if begin, destroy [begin, end) with 0x1406F5FD0 (inline range helper taking the two values, so end is cached), then deallocate begin via 0x1406DC3E0()->Free (inline helper with its own null test, so begin is reread); then begin/end/capacity = new, new+size, new+cap.

Residue: the last three stores are scheduled differently (the original stores +8 before +0x10 and restores rbp after; ours stores +0x10, restores rbp, then +8). Tried local pointers, reversed source order, reference locals, &pNew[n]: no change.
