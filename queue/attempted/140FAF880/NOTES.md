
## 2r-uct3 (claude), 2026-12-19 23:55:16

# 0x140FAF880 selection sort by float key

candidate.cpp is the shape: for each last slot, scan down to the start keeping the entry with the largest key (ties go to the lower address, `>=`), swap it into place. 218 against 221 bytes: the scan is unrolled by four in both, but the original turns all four picks into cmov with a running maxss, where ours branches on the first three and uses cmov only on the fourth. Looks like a profile (PGO) if-conversion choice.

Tried: `>=`, `<=` reversed, `!(<)` (213), a separate running max local (181 differ, maxss gone), ternaries in three orders (unrolling disappears, 80 bytes), `p >= pBegin` and `p != pBegin` loop bounds.
