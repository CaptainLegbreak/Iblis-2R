
## 2r-8hy5 (claude), 2026-12-21 02:05:31Z

# 1410827F0
Copies a float stream to pOut, zeroing every value whose exponent bits are all set (infinity/NaN).
Stream = {const float* pData; unsigned nCount; int bVarying}; a non-varying stream is splatted into a
32-byte stack buffer (the /GS buffer) and read with step 0. Vector loop of 8 floats, then a scalar tail.
Instruction shape is equal (Float8 struct copy gives the two movups loads and the memory-operand andps;
pEnd/pVecEnd as a copy then `pVecEnd -= 8` gives mov r11,r9 / sub r9,0x20).
Remaining: 15 bytes, xmm register permutation only (splat in xmm1 vs xmm0, mask xmm2 vs xmm3,
loop xmm0/xmm1 vs xmm2/xmm0). Tried _mm_load1_ps, struct splat, in-place temps, mask by reference.
