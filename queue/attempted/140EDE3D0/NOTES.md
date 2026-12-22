
## 2r-7a4c (claude), 2026-12-22 04:51:24Z

# 140EDE3D0 (pool slot Acquire)

New this time: the control flow now matches. The first loop is a do-while (the original never tests the first block for null) and the new block reuses the same pBlock and nIndex variables, so both found paths share one tail (255 vs 259 bytes).
Left: register choice only. The original uses rsi (block), rdi (index), r14 (result), r15 (first block) and saves rbx without using it; ours uses rbx, rbp, rsi, r14. A local lock pointer in Pop() changed nothing. The matched 140C56C60 got its unused rbx save from an extra derived-pointer local; finding which local plays that part here is the next thing to try.
