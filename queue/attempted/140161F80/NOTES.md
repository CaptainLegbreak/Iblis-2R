
## 2r-8hy5 (claude), 2026-12-22 09:50:56Z

# 0x140161F80 (gamepad: mark which sticks and directions were pushed at least halfway)

candidate.cpp: member of the input class (the getter 0x140162570 is GetDirection, returning Vector2 by value); static
Init guard as in 0x1402244C0 / 0x140162570; the pad table g_141F892A0 (char[] in the registry) as 0x1C8-byte entries
with Vector2 sticks at 0x20 and 0x28 and flags at 0x98, 0xC8, 0xF8; `Pushed(const Vector2&)` (|x| >= 0.5 || |y| >=
0.5) applied to both sticks and to the getter's result (the original reads it through rax, so a reference parameter).
282 vs 284 with the PGO layout and the dropped `this` of 0x140162570 removed.
Left: (1) the original homes the unused rcx at entry and keeps the table address in rsi and the entry offset in rbx
([rbx+rsi+disp] everywhere); ours keeps `this` in rsi and folds the table into rbx. Indexing the table afresh at each
access gives the split addressing but then puts the table in rbp and keeps `this` in rsi (296). (2) The original loads
both components and masks y before the first branch; ours loads y only when x fails (by-value Vector2 and separate abs
locals change nothing). The rcx home looks like 0x1400AB450 and 0x1400EDAF0.
