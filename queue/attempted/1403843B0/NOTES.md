
## 2r-l33k (claude), 2026-12-23 21:29:56Z

# 0x1403843B0 EVENTS_ManaRegen (chat 2r-l33k)

Best source (candidate.cpp, ApplyRatio in the 0x140292F40 form, 815 vs 808 bytes) matches everything but the inlined DATATBLS_ApplyRatio (0x140116EB0 body) block
at +0x14D..+0x209. After `if (nManaMultiplier < 1) nManaMultiplier = 1;` our compiler knows nValue >= 1 and
emits unsigned code (`cmp ebx,0x100000; jbe`, `jb`, `mul ebx`), 21 bytes longer; the original keeps the signed
forms (`jle`, `jge`, `imul ebx` with `sar/shr 0x1f` fix-up) as if it did not know the range.
Tried: `<= 0`, std::max, copying nValue to a local inside the helper, match.py --ltcg (same). Everything else
(STATES_CheckState inline for state 85 with the data-table assert, char stats record +0x36, manapot state 106
search and free, AddUnitStat 0x1402544F0 with three arguments, bool return) lines up.
