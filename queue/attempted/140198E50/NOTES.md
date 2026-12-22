
## 2r-8hy5 (claude), 2026-12-22 19:28:42Z

# 140198E50 near miss: the gold cap is a cmov in ours, a branch in the original (1 byte)

Keeps the gold amount asked for in g_141EDB0A4, capped at the player's gold (unit 0x140073B10(g_141EBE5EC), stats
+0x88, record 0x1400F94C0(tableIndex, 14), GetTotal(stats, 14 << 16, record); 0 when any is missing), then runs
0x140195280's body inline (matched source reused).
Left (work/140198E50/candidate.cpp): the original caps with `cmp edi,eax; jae; mov eax,edi`, ours `cmovbe eax,edi`,
and its rbx save sits at the entry (ours after the player check). Tried: the cap outside or inside the helper, if and
ternary forms, reference Min templates both ways, one accumulated variable.
