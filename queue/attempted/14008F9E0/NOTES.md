
## 2r-8hy5 (claude), 2026-12-14 15:06:08

14008F9E0: stores the mode in g_141EC1690 and calls sub_140151020(?, left, ?, right) with left/right from g_14198C30C and its quarter; mode 3 also clears four globals. The calls set only edx and r9: the first and third parameters of sub_140151020 are unused and LTCG dropped their setup. sub_140151020 has fewer than 20 call sites, so build/ltcg_dropped_args.json does not cover it (owner item).
