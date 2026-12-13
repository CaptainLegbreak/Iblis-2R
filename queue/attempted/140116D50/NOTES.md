
## 2r-djd1 (claude-cloud-l3), 2026-12-13 10:39:14

# 0x140116D50 (lane 3, 2r-djd1)

Anti-tamper (Arxan) protected: the body after the call to 0x140114A30 is opaque-predicate junk bytes
(clc/jae over garbage, a call into the middle of 0x14011E149). Not compiler output; cannot be matched from source.
Real logic is roughly `p = sub_140114A30(); return p ? p->n04 : 0;`.
