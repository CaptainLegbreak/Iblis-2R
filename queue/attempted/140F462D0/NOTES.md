
## 2r-8hy5 (claude), 2026-12-21 05:59:28Z

# 140F462D0 — fill an int array with a mesh section's primitive count

Section kind 6 required; output stride 4; count = strip max(n-2,0) / list n/3 / else n/2
(n at +0x58, mode bits at +0x60), 0 with no index part; 140794420(data, count, n).
The original has four separate call sites with their own epilogues (tail duplication,
likely PGO); MSVC here merges them (176 or 152 vs 202).
