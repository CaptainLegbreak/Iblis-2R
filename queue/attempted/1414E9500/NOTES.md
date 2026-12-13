
## 2r-djd1 (claude-cloud-l3), 2026-12-13 13:14:02

# 0x1414E9500 (lane 2r-djd1)

Move constructor of an intrusive tree whose header node is the tree itself (parent/left/right/colour, count at +0x20): init empty, swap headers with the source, take the count (source count = 0), re-anchor own header (empty: self pointers; else root->parent = header), reset the source's left/right to itself.

Best: 106/106, 28 bytes differ (candidate.cpp). Only the count=0 store is scheduled later than the original (original: left, count, parent, colour, right, then the swap loads with the source first). Treating header+count as one struct makes the count store early but then the source's count is no longer known zero (119 bytes). Tried header swap in both orders, nCount in the init list, struct-swap, scalar count swap.
