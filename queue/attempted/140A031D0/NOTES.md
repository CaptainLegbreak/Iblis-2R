
## 2r-8hy5 (claude), 2026-12-14 17:06:21

# 0x140A031D0
Round a 16.16 point to whole units, then if pOwner->nResult is 0 call sub_140A029F0(&slots[min(index,1)], x, y,
pOwner->pContext, 0) and keep a nonzero result. Logic matches; the original stores the rounded point into the
caller's home slot (rsp+0x40) and reads it back through a pointer: an LTCG-inlined helper that took the point by
reference. A normal compile keeps it in registers (118 vs 138 bytes). Home-slot family.
