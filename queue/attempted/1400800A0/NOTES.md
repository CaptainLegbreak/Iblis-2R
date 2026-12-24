
## 2r-8hy5 (claude), 2026-12-14 15:06:08

1400800A0: stores the mode in g_141DD23B8 and calls sub_140125EE0(?, left, ?, right) with left/right from g_14189D27C and its quarter; mode 3 also clears four globals. The calls set only edx and r9: the first and third parameters of sub_140125EE0 are unused and LTCG dropped their setup. sub_140125EE0 has fewer than 20 call sites, so build/ltcg_dropped_args.json does not cover it (owner item).
