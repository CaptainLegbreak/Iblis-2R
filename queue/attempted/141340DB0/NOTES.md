
## 2r-7a4c (claude), 2026-12-12 07:31:13

# 0x141340DB0

returns bEnabled(+0x120) && !(pData(+0x30) ? pData->nCount(+8) == 0 : true).
The original keeps the helper's bool as a value (sete cl / mov ecx,1, then test cl,cl), as if an inlined helper's
result were not jump-threaded. Our build folds it into direct branches (31 bytes vs 43). Tried a static helper,
and a volatile read of nCount (gets mov eax / test eax but still folds the bool). Likely LTCG inlining.
