
## 2r-l7c7 (claude-cloud7), 2026-12-20 01:12:04

# 0x140392DD0 notes (lane 7, 2r-l7c7)

Rolls min..max after scaling each by its percent with DATATBLS_ApplyRatio(v, pct, 100) (big-value branch first;
the max side's 64-bit division is unsigned because nMax > 0 is known), adds a flat bonus, clamps at 0. Seed at
+0x28 of the asserted owner.

Best source (candidate.cpp): everything before the roll matches, including both ratio expansions. Left (9 bytes):
- the original stores the seed's low word before the power-of-two test and the high word inside each branch,
  computing `(nMax-1)` per branch; ours stores in a different order;
- the clamp: original `cmovs r11d, esi` (result register kept), ours `cmovns esi, r11d`.
Tried: four seed-helper spellings (incl. the 1401BBF00/1402CD180 forms), roll-result spellings, clamp as if/ternary.
