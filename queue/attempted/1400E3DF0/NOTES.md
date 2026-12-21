
## 2r-l7c7 (claude-cloud7), 2026-12-21 23:23:08Z

# 0x1400E3DF0 (2r-l7c7, 2026-12-21)

blz vector of 16-byte elements: InsertGap(pos) opens one slot at pos and returns, through the hidden result, {first, assign-end, last}: in place with pos before the last element: move the last element up one (uninitialized), move_backward [pos, end-1) and return {pos, pos+1, pos+1}; in place otherwise: move [pos, end) up one and return {pos, old end, data+index+1}; when full: capacity max(cap*1.5, size+1) through the bitfield, allocate through a local Allocate pointer, move [data, pos) and [pos, end) around the gap, free old storage when owned, return {gap, gap, gap+1}. The size is stored (old+1) first. candidate.cpp has all of it.

Left: 533 vs 550, register allocation and address arithmetic (the original keeps the old size in rsi and the result in r15, computes data+old-1 as (data-16)+old*16 and reuses index+1 as a scaled index). A shared index+1 variable and building the last element's address from the data pointer didn't change it.
