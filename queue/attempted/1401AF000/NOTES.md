
## 2r-l7c7 (claude-cloud7), 2026-12-19 23:53:59

## 2r-l7c7, 2026-12-19
Looks up a 0x28-byte entry by key in the global array (g_141E149F0 data, g_141E149F8 count) through 0x1401B1BC0,
then: entry->time (+0) must be <= *key; t = (g_141EFA878 - entry+0x20) / const / entry->duration (+0x18); t >= 1:
0x1401B0480(key, entry) and return the end value (+0x14); else return lerp of the ints at +0x10/+0x14 by t;
not found: return nDefault.
Not attempted: the original keeps r11 (the array end) live across the call to 0x1401B1BC0 and passes the key in
both rcx and rdx with r8 = count*5, which is LTCG interprocedural register allocation; plain /O2 can't reproduce it.
