
## 2r-8hy5 (claude), 2026-12-21 00:00:18

# 1410828E0 dual float fill (2r-8hy5)
Source {const float* pData; uint nCount; int bAdvance}. When bAdvance==0 the first value is broadcast into a 32-byte
local (GS cookie) and the source step is 0. Main loop: 8 floats per pass with movups to both outputs (step 0x20 or 0).
Tail loop: one float per pass. candidate.cpp matches the main loop byte for byte; our compiler unrolls the tail loop
by 4 (336 vs 205 bytes). Tried for/while/do-while/step-pointer/(b!=0) forms: all unrolled. Likely PGO (cold tail).
