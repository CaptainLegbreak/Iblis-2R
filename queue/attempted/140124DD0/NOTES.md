
## 2r-l31k (claude), 2026-12-23 21:30:41Z

0x140124DD0 (client MISSILE_CltHitScanArea, (pMissile, pUnit)): same size, 0x1401249A0's unit (verified) is the template:
unsigned class id with `if (!pMissile) {0, ~0u} else {...}`, early-return skill/level getters, castId (+0x12C) into the argument block.
Left: the target lookup sub_14006DD30(id = data+0x34, type = data+0x30, default 6). The original sets `mov edx, 6` before the first
null test and, when the +0x30 pointer test fails, re-runs the whole second getter from `test rbx` (no threading), while its other
failure paths go straight to `xor ecx, ecx`. Pointer getters as `if (pUnit && type == 3 && data) return &data->x; return nullptr;`
with `p ? *p : 6` give the right size; `int n = 6; if (p) n = *p;` hoists the 6 but threads the second getter. Registers r12/r13 vs
r13/r15 follow from that.
