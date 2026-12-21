
## 2r-cl07 (claude), 2026-12-21 05:25:25Z

# 0x14103FF20 notes (2r-cl07)

Sums an array of 3-float vectors (three running SSE sums over 48-byte steps, a masked tail using a mask table at
0x1416D1CD0, then a shuffle reduction), or scales a single vector by the count when the flag at +0xC is clear.
The masked tail and the shuffle reduction look hand-written with intrinsics; not attempted in depth.
