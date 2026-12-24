
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 02:29:17Z

# 0x140675760 (lane 4, 2r-l4k9)

Runs per-component-type handlers: for each component (0x28 bytes; ops table at +0x18, data at +0x20) from last to first, gets its type key through ops->GetType(&key) and binary-searches a sorted {id, handler} table (first g_141D3A190/g_141D3A198, then g_141D3A170/g_141D3A178), calling handler(container) on a hit.

best.cpp: frame and code shape now match (a 24-byte key with an empty constructor avoids the /GS cookie and gives the 0x40 frame; the tables are read inside the loop through template reference parameters). Left: the original materialises the element pointer (begin - 0x28 + offset) and reads the vector end before the begin; ours folds the -0x28 into the two loads and caches begin, and loads the key id after the empty-table test.
