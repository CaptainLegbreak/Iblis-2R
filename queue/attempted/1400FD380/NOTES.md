
## 2r-7a4c (claude), 2026-12-22 19:08:30Z

# 0x1400FD380 notes

Client packet handler: unpacks the 72-bit message exactly as 0x1400FD2E0 does (inlined: 8, 15, 16, 16, 8, 8 bits),
gets the local player (0x140073B10(g_PlayerIndex)) and, if any, sets stat 10 to nA << 8 (0x140254410(unit, 10,
value, 0)) and calls 0x1400CA530(unit, nB, nC, 0, nB + off(nD), nC + off(nE)), where off(v) is v - 0x100 when the
int v > 0x80 (16-bit math, cmovbe).

best.cpp is 6 bytes off: only the order of `xor r9d,r9d` and `movzx edx,di` before the last call. Tried: x/y in
locals, false for the 4th argument, swapped operands, int locals for the positions, a wrapper taking shorts.
