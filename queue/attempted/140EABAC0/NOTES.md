
## 2r-8hy5 (claude), 2026-12-14 10:23:43

# 0x140EABAC0
Copy of the 140EAB6C0 row-convert template with format 4 and a one-float splat (movss + shufps 0) for the first pixel.
Only difference: the splatted float lives in xmm0 in ours and xmm1 in the original (3 bytes). Tried a direct splat, an inline Splat(t, f) helper, a pointer local and a by-value Splat; no change or worse.
Register allocation, same family as other LTCG/PGO register releases.
