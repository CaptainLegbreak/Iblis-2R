
## 2r-8hy5 (claude), 2026-12-14 16:12:17

Shape is right (unregister via 0x1409A3300(g_141C1D818, 0x13, p5C8), release p5C0 to g_141C1C7A8 pool via 0x14088FB00, reset parts at +0x5D0/+0x838 with 0x1409143E0, then 0x1407E4300 on +0x838 and tail call on +0x5D0).
Original hoists &partB into rdi before the test and turns rbx into this+0x5D0 on both paths; ours keeps rbx = this and recomputes with lea (140 vs 137 bytes). Tried member dtors, hoisted locals and split returns. Looks like LTCG/PGO pointer CSE.
