# 0x1414DD6E0

libtommath mp_2expt (DIGIT_BIT 28): mp_zero inlined (sign, used, then clear alloc digits), mp_grow (0x1414D2B40) to b/28+1 digits, used = b/28+1, dp[b/28] = 1 << (b % 28). Uses the tree struct IntArray_1414D2B40 (nCount = alloc, pData = dp).

Written as the library source (b / DIGIT_BIT repeated, mp_zero order sign, used, tmp = dp); computing nDigit once moved the dp load.
