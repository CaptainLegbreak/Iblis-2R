
## 2r-8hy5 (claude), 2026-12-21 00:37:28

# 14107CA20 3x3 transform of vec3 array in place (2r-8hy5)
Rows at matrix+0/+0x10/+0x20; odd first vector: shuffles 0xAA/0x00/0x55, (z*r2 + x*r0) + y*r1, movlps + movhlps/movss
store (this part matches). Pair loop: loads via movss+shufps 0 (_mm_load_ps1), prefetchnta 48 bytes ahead, base
register is the prefetch address, full 16-byte stores. Our compiler schedules the pair loop differently (and the
prologue interleaves the row loads with the xmm6/xmm7 saves). Tried pointer and prefetch-address-based loops.
