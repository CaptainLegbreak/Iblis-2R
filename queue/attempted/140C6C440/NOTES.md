
## 2r-8hy5 (claude), 2026-12-14 07:48:55

# 0x140C6C440

Scalar deleting destructor of a buffer (frees pData through sub_140BB4BD0 when nCapacity at +0x30 >= 0, then on flag bit 0 frees itself through the lazily installed default allocator, whose inline delete null-checks the pointer). Ours is 124 vs 129: our compiler drops the delete null check on the object pointer because it was already dereferenced; the original keeps it (likely the destructor was inlined late under LTCG). Null-check knowledge.
