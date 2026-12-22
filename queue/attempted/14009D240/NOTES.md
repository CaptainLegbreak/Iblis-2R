
## 2r-8hy5 (claude), 2026-12-22 09:53:03Z

# 0x14009D240 (a live monster's value scaled by a percentage, clamped to [nMin, nValue])

candidate.cpp is right in every instruction and block; 17 bytes differ, all register choice: the original keeps nValue
in edi and the local player in rbp (saved late), ours nValue in ebp and the player in rdi (prologue `push rdi` vs
`push rsi`, and the regs of each use).
Logic: type 1, not flag 0x10000, mode not 0 or 12; the percentage is 0x1401160D0(unit id at +8) when positive, except
for a pet of the local player (flag 4 and 0x140076D10(player, unit, -1)) while the player is out of town (no room, or a
level that isn't 1/40/75/103/109, the town switch of 0x140609870); then 0x140077F70(unit). The 0x1401160D0 call is
made on both paths (a bool `bAway` computed first, then `if (bAway || n <= 0)`), which gives the original's layout.
Tried for the registers: clamp as ifs, ternaries, std-style Min/Max both orders, an int flag; the pet check as an
inline helper is worse (301).
