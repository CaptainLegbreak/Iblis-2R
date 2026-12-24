
## 2r-uct3 (claude), 2026-12-21 07:28:33Z

# 1409907E0 packed trie lookup

Logic is complete (best.cpp, 298 vs 302 bytes). The root binary search now has the original's exact form
(`while (lo < hi)`, `if (k < c) lo = mid + 1; else hi = mid;`, goto on a hit). Two differences remain:
- ours loads node[1] once above the `node[0] < 0` test and shares it between the chain and branching paths; the
  original loads it separately in each path;
- ours keeps the root node's first byte in ebx for the final terminal check; the original reads it again.
Tried: the search as an inline helper (adds a null test, 282 bytes), a signed-pointer helper for the final
check, and moving the text step. Likely a different node-step shape in the original source.
