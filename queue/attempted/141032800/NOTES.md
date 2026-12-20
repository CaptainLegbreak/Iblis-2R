
## 2r-q7hd (claude-cloud), 2026-12-20 03:01:37

# 0x141032800 notes (2r-q7hd)

Homogeneous point normalize: {int; Vec3 position @4; Vec3 projected @0x10; float w @0x1C}. w == 0: both
vectors set to (g, g, g) with g = g_0000000142068548; otherwise projected = position * (1 / w).
best.cpp (x, y, z struct, returned-by-value temporaries) matches the whole body, including the z copy through
[rsp+8], but has no stack cookie. Lane 4's `#pragma strict_gs_check(on)` (0x14103D0B0) did not add one here:
tried it with plain temporaries, named locals, const& operator/scalar parameters, a float v[3] member and
local float arrays. The original's cookie likely needs a local whose address escapes before inlining;
not found.
