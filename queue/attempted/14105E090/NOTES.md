
## 2r-djd1 (claude-cloud-l3), 2026-12-13 11:40:51

# 0x14105E090 (lane 2r-djd1)

Writes bounds {(-w,0,-w), (w,h,w)} from floats at +0x60/+0x64 into the out pointer. With a Vec3 {float v[3]} that
has an (x,y,z) constructor, the second corner already compiles exactly like the original (unpcklps pair + the third
float spilled and reloaded as an int). The original also builds the first corner in a stack temporary and keeps a
/GS cookie (frame 0x38) even though both temporaries were optimised to spills: the cookie was decided while the
Vec3 code was still out of line, i.e. cross-module LTCG inlining. In one unit our arrays are scalar-replaced, so no
cookie (69 vs 104). Didn't try #pragma strict_gs_check (not source).
