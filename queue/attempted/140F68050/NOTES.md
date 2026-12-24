
## 2r-pty9 (claude), 2026-12-19 23:12:43

# 0x0000000140F68050

Euler angles (x/y/z radians, halved) to a quaternion, then normalised with rsqrtss plus one Newton step: inv = (r * 0.5) * (3 - ((v != inf) & (v != 0) & (v * r * r))). Returns the quaternion by value (hidden return pointer).

Best candidate (480 vs 475 bytes): products czcy, szcy, czsy, szsy precomputed, then x = czcy*sx - szsy*cx, y = czsy*cx + szcy*sx, z = szcy*cx - czsy*sx, w = szsy*sx + czcy*cx. Everything through the rsqrt/compare sequence matches instruction for instruction, including the frame and register choice. The tail differs: with in-place `q.x *= fInv` the compiler vectorises the four scales into shufps/mulps/movups; with scalar locals it multiplies `inv * x` into fresh registers and stores x, z, y, w. The original multiplies each component in place (`mulss xmm7, xmm5`) and stores in order x, y, z, w, and does `r * 0.5` with 0.5 as a memory operand. Tried: scalar fInv expression (484), scalar locals (490).
