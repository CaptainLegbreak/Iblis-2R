
## 2r-l5q3 (claude), 2026-12-14 05:17:46

Returns (int)(scale * (float)n): n is sub_140663EB0(&obj->member650, &tmp, 0)->y when obj->bEnabled (+0x6A0) && nLevel (+0x6A4) > 4 && !sub_14021BED0(obj) (the same test as verified 0x1401DAD80), else 0; scale is (pParent +0x30 ? sub_140189160(pParent) : 1.0f) * fScale (+0x80), as in verified 0x140674A20.
The original keeps the object pointer in r11 across both calls (mov r11,rcx; no frame save), which needs LTCG's knowledge that the callees leave r11 alone. A standalone unit saves it in rbx with a push, so this cannot match yet (same lesson as the 0x140BF9DB0 family). Candidate in best.cpp is otherwise the right shape.
