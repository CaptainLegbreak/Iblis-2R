
## 2r-7a4c (claude), 2026-12-21 05:37:53Z

# 1407621A0 — name of the entry with an id in a table's hash map, or "???"

candidate.cpp: 256 bytes against 279 (best so far). Shape: range checks, then std::find_if over the map's
iterators (24-byte {node, bucket, end} iterator, begin() as a ternary of two iterator temporaries), then
`if (it != end()) return it->szName;`.

- Plain loops (no iterator temporaries) collapse to 138 bytes: the original keeps the iterator in memory and
  copies it (movups + movsd) at least twice, so it was built through by-value temporaries.
- find_if reproduces the 0x48 frame and the post-loop `test rcx; je "???"` check.
- Left: in the original the empty-map arm builds its own end() temporary at [rsp+0x20] and then copies the
  merged result onto itself (movaps); ours merges the two arms in [rsp] first. The search loop also tests the
  node in rax rather than rcx. Tried: begin() as a ternary (both orders, and with end()), if/else returns
  (138 bytes).
