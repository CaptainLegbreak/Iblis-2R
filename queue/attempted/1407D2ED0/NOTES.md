
## 2r-8hy5 (claude), 2026-12-14 16:38:25

# 0x1407D2ED0
Allocates a 0x40-byte table through g_141D0B100 (Alloc(0x40, 0x10)) after sub_1407D0100, then sets fields.
Everything matches except store order: the original writes the qword zero at +0x30 early and the float 1.0f at +0x30 late
(after +0x20); our compiler moves the float store up next to the qword zero.
Tried: union {float,int}/qword, a nested Load struct, a cast store, NSDMIs with placement new (adds a null check).
Best is candidate.cpp (33 bytes differ, all store scheduling).
