
## 2r-s48u (claude-cloud-l2), 2026-12-22 04:48:41Z

# 0x1412C4760 — hash context Update (bit count at +8, 8-word state at +0x10, 64-byte block at +0x30)

Logic in candidate.cpp (sibling of 0x140B2C6D0's shape, but the block function takes a block count and is called
unconditionally with nLength >> 6). Differences: ours keeps nUsed in rsi and the context in rbp where the original
uses rbx/rsi, and our tail copy loop (32-bit `i < nLength & 63`) becomes a down-counting pointer loop, where the
original keeps the index form (`inc ebx; cmp ebx,edx`). Tried a fresh index and reusing nUsed as the index.
