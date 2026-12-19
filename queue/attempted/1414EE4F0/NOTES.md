
## 2r-s48u (claude-cloud-l2), 2026-12-19 22:15:35

# 0x1414EE4F0
make_shared of a 0xA8-byte object (vtable 141820868, a 16-char SSO string at +8, then 1415167D0(this)) in a 0xB8 control block
(vtable 1417320F0, as matched 1413E38E0). Free function returning the shared pointer (hidden pointer in rcx).
Same length, only the order/registers of the stores inside the inlined constructor differ (original hoists the 0x800..0F capacity
into rdx and computes the buffer address late). All 120 orders of the five stores tried; none matches.
