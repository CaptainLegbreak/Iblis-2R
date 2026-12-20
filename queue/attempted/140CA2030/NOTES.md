
## 2r-cz7q (claude), 2026-12-20 02:29:51

# 0x140CA2030 (element size of a view divided by a block factor) — chat 2r-cz7q

Logic settled (best.cpp, 265 vs 268 B): *pBlock = 0; by resource type (+0xC): 0 -> block 8, or 1 when kind (+0x14)
is 0 or 0x11 or flags +0x5C bit 2; 1 -> 0 if the view's bit 0 is set, else block 4 for 8 samples, else 1; others ->
block 1 and: 2 -> 0, 6 -> like 3 only with flags +8 bit 2, 4 -> the format (+0x58) itself, 3 -> table. Table =
g_1416B2480[bsf(samples)+1 or 0][format] (format read first). Result size / block (the block kept in a local), 0 when
the block is 0.
Left: (1) the original checks 4 before 3 but lays the case-4 block out after the texture path; ours keeps it inline;
(2) in the default path the original tests the view flag with `test byte [r10],1`, ours reuses r8b (= 1). Tried an
inner switch (lowered as a sub chain), two if-chains, a 1-bit bitfield for the flag.
