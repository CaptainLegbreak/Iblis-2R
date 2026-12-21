
## 2r-8hy5 (claude), 2026-12-21 00:51:27

# 1410D2ED0 (2r-8hy5)
Constructor copying a position/scale block and building a reciprocal-scale Vec4 (1/x, 1/y, 1/z, 1/w via divss + shufps inserts), then 0x1407E3050 (IPRA: rcx/rdx survive the call) and member inits. Vec4 insert scheduling + IPRA; not attempted to the end.
