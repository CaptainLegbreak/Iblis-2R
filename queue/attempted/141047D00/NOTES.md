
## 2r-8hy5 (claude), 2026-12-21 04:22:38Z

# 141047D00 — read the top 1..4 floats of a value stack as a Vec4 (splat / repeat / w=0 / full)

Best: candidate.cpp, 12 bytes off, same size. Keys: `_mm_set_ps1` for the splat (gives movss+shufps),
nComponents compared from memory each time, case 1 indexing with `nTop - 1` directly and the later indexes as
locals declared just before their case. Left: a permutation of r9/r10/r11 (original top=r11, top-1=r10,
top-2=r9; ours top=r9, top-1=r11, top-2=r10). Tried local copies of top/pointer (219) and earlier index locals.
