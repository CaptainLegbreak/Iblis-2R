
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 17:57:56

# 0x14054B7B0 (lane 2r-l4k9)
Defaults constructor. All scalar fields and values are right (best.cpp, c18-style mem-initializers give every store).
Open: the two 16-byte members at 0x50/0x60 come from one aligned load of an all-zero .rdata constant
(g_1416530B0, movaps once, stored twice), loaded first. Tried: float[4] zeros / value-init / default ctor (xorps or
qword zero stores), Vec4 ctor with 0s, extern const Vec4 copy (movups twice, two loads), __m128 members copied from an
extern zero-vector union (same). Likely an LTCG-known const global (e.g. a math library zero vector) from another unit.
