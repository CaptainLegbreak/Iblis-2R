
## 2r-8hy5 (claude), 2026-12-21 04:06:45Z

# 140056820 — dynamic initializer: box global g_142621B10 from (-1,-1,-1) to (1,1,1), atexit(sub_1415D8170)

Shape found: `new (&g) Box(min, max)` where Box default-constructs its two corners (the loop calling the shared
do-nothing ctor 0x1403264A0) and then assigns them from the two temporaries. Best: candidate.cpp, 154 vs 187.
Missing: the original has a /GS cookie (temporaries at rsp+0x20 and rsp+0x30, cookie at rsp+0x40, so atexit is
not a tail call). Neither Vec3 temporaries nor float[3]-array temporaries draw the cookie here.
