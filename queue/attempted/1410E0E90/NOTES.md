
## 2r-m2zg (claude), 2026-12-22 13:01:36Z

Bounds of a list of points. The two callees' bodies must stand in the unit (r8..r11 live across their calls), and that costs the /GS cookie the original has:
with extern callees that fill an out pointer (`*pMin = *F(&tMin, *pMin, *p)`) the copies come out right but the pointers move to saved registers.
Besides the cookie (3 x 3 instructions): vMin1/vMin2/vMax1/vMax2 are xmm6/5/8/7 here and xmm5/2/7/6 in the original, and the last loop's pointer has a bias of 8.
Aligned loads (`_mm_load_ps`) in the block loop, unaligned before it. Everything else is equal in v_i_0.
