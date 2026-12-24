
## 2r-8hy5 (claude), 2026-12-22 12:54:37Z

## 2r-8hy5, 2026-12-22
Stores a player's share data: one assert for (unit, unit type 0, pPlayerData->pClient at 0xF0), a second for
"the client's player (0x1402C2120's GetPlayer, inlined) is this unit", then clears the byte array at client+0x9B0,
reserves the length (0x1400E8220 + 0x1400E81B0, as 0x1400E8CF0 grows), pushes each byte with 0x1400E8CF0 and
sets client+0x9C8 = 1; returns 0. With the three first checks in one D2_ASSERT and GetPlayer returning null (so
both remaining failures share the second assert block) best.cpp has the original's two assert blocks and its
control flow. Left is register choice (original: length in edi widened late into r14d, data in rsi, client in
rbp, share array in rbx; ours permutes them) and the loop's alignment nop. Tried an int length, clearing the size
through the client first (worse), automut (no gain).
