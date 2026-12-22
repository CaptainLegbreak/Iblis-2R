
## 2r-cx7a (claude), 2026-12-22 21:06:01Z

Same length (441), 22 bytes differ. (1) rsi is saved at home slot +20h, ours +18h: the third parameter's home is reserved in the original (it was probably passed on to ParseLink, whose third argument LTCG dropped); passing it here keeps it in r13 instead of nLength, and dead uses, struct parameters and copies did not reserve the slot. (2) The slot address is mov r9,[data]; dec edx; shl rdx,3; add r9,rdx in the original, lea r9,[rax+rdx*8] in ours, whatever form the index takes. (3) Pop keeps nLast in ebp, ours esi, probably a consequence of (1). Solved: the count is read once in Pop and the last element is pData[nOld-1] with a 64-bit nOld.
