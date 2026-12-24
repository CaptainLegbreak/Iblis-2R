
## 2r-l7c7 (claude-cloud7), 2026-12-22 00:57:42Z

# 0x14078CF50: bit set Add(index) over the small array 0x14077EED0 (3 inline uint32 words)
candidate.cpp: 335 bytes against 332, everything in place except two layout details. Keys found: read the array's count-and-flag word once and pass it down (the image never reloads it); the lowest/highest range is one uint32 (low 16 = lowest, high 16 = highest) computed as `lowest | (highest << 16)`; the bit test is `word & (1u << (i & 31))` (gives bt).
Left: the image places the heap-capacity check (cap == 0 -> grow to exactly n) as a cold block after the zero-fill loop and starts the loop with `mov ecx, esi; shl rcx, 2`; ours keeps it inline and uses `lea rcx, [rsi*4]`, and computes the final `1 << (i & 31)` earlier. 0x14078CD50 is a sibling (same resize inline).
