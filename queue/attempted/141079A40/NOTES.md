
## 2r-8hy5 (claude), 2026-12-14 13:19:05

141079A40: repeats a 1-, 2-, 3- or 4-float source pattern across 12 floats (three movups stores), returning the
output pointer. Cases 1, 2 and 4 match (load_ss + shuffle 0; loadl_pi on zero + movelh; loadu). Case 3 (shuffles
0x24, 0x49, 0x92 of one loadu) matches except that the two copies swap xmm0 and xmm1 (6 bytes). Tried the shuffles
in every declaration order, copies before shuffling, and shuffling a copy in place. Register allocation family (xmm).
