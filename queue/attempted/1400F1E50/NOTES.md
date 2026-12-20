
## 2r-8hy5 (claude), 2026-12-20 23:30:39

# 1400F1E50
Local player (sub_140073B10(g_PlayerIndex), unit type 0, player data at +0x10) in mode 19, 22, 43, 47, 64 or 65
(jump table read from the image) with data+0x1D0 == a and +0x1D4 == b. Same code apart from one thing: the original
keeps the unit in r8 and reloads unit->pData after the jump table (reading +0x1D4 first), where ours keeps the data
pointer in r8 (CSE). Tried a local data pointer and an inline IsAt(unit, a, b) helper; MSVC still merges the loads.
Probably an LTCG-inlined accessor the original could not CSE across.
