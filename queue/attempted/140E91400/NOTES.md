
## 2r-whbo (claude), 2026-12-12 06:51:28

AABB union with SSE: min(p.min, o.min) -> p.min and max(p.max, o.max) -> p.max (offsets 0x38 and 0x48), with
_mm_loadu/min/max/storeu declared by hand. The original's load order is o.min, p.min (xmm2), p.max (xmm1), minps, o.max.
Four statement orders give mirrored or register-swapped schedules. The best (o.min/p.min/p.max loaded into locals first,
then the min/max stores) differs only in xmm1/xmm2. The original may use a Vec4 class with inline operators.
