
## 2r-8hy5 (claude), 2026-12-20 23:34:58

# 140765CF0
Shape volume by type byte at +0x20, index at +0x24: 0 sphere (table +0x640, 32 B, r at +0x10: r*4.18879*r*r),
1 capsule (table +0x658, 48 B: __m128 start, end at +0x10 loaded unaligned, r at +0x20: sphere term + r*pi*r*length,
length via subps/mulps/shufps 0x99/0x55/sqrtss), 2 box (table +0x670, 80 B, stored volume at +0x3C), else 0.
Constants read from the image: pi at 0x1418227A8, 4/3 pi at 0x141822810.
All instructions match except the capsule's register assignment: the original loads r into xmm2 first and builds
the pi term in xmm1 (so pi is the first constant referenced), ours builds the sphere term in xmm1. Tried every
operand order of the sum, separate locals, an area temp, and SphereVolume/CylinderVolume inline helpers.
