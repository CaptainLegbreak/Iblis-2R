
## 2r-8hy5 (claude), 2026-12-14 16:01:34

# 140171FB0 scalar deleting dtor (frees data through sub_140BB4BD0, then self through GetAllocator)

Everything matches up to the final free: the original keeps `if (this)` before GetAllocator()->Free,
ours drops it because `this` was already dereferenced (5 bytes). The kept null check points to the
dtor/delete being joined late: LTCG late inlining.
