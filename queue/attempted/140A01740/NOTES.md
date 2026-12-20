
## 2r-8hy5 (claude), 2026-12-20 23:19:35

# 140A01740
Scales an entry's items (entry stride 0xCC at table+8: count, 16 items {in, out, out rounded to 64}, 16.16 scale at
+0xC4) with round-half-away-from-zero ((x - (x<0) + 0x8000) >> 16); items after the first snap to the first's value
unless |v - first| >= 128 (first re-read through a pointer each pass). Structure and loop now match; left: register
choice in the loop (original base in edx, abs in eax via cmovns; ours base r8, cmovs) and the loop alignment padding
that follows from it. Tried four spellings of the abs/select; none changed the allocation.
