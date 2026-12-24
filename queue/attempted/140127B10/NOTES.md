
## 2r-7a4c (claude), 2026-12-13 23:33:35

# 0x140127B10 (record four values and the current tick in globals when a check passes)

Closest: 112 vs 113+1 (114) bytes. Everything matches except that the original loads the tick from g_141D22448->+0x8 into r8d (REX prefix, 2 extra bytes), where ours uses ecx. Tried a local for the clock pointer, early return, unsigned types, and a local for the object. Likely an LTCG register choice.
