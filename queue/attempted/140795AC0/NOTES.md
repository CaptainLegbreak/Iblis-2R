
## 2r-mkh0 (esk), 2026-12-17 03:35:20

163/163B; ordinary cleanup31 differences around clear/load/call-argument scheduling. Native zeroes40/38/30/28/20 usingRAX0 with RCX=stack set before the clears, then loads B8. Ours hoists B8 before clears and sets RCX later. Explicit memory boundary makes B8 late but RCX stays late29diff. True member Stack::Pop same29. Qualified five ownership fields28 but B8 early, removed. Four compiles, all offsets/counts/cleanup order grounded; final source restored ordinary member API without qualifiers or barriers. Native stack-pop source itself verified separately. Original guarded image; recovered pages excluded.
