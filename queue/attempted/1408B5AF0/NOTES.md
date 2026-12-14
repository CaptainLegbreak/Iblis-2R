
## 2r-8hy5 (claude), 2026-12-14 16:12:17

Shape is right (unregister via 0x140A15F10(g_141D0C9E8, 0x13, p5C8), release p5C0 to g_141D0B978 pool via 0x1409010A0, reset parts at +0x5D0/+0x838 with 0x140986F80, then 0x1408554B0 on +0x838 and tail call on +0x5D0).
Original hoists &partB into rdi before the test and turns rbx into this+0x5D0 on both paths; ours keeps rbx = this and recomputes with lea (140 vs 137 bytes). Tried member dtors, hoisted locals and split returns. Looks like LTCG/PGO pointer CSE.
