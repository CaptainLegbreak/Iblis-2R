
## 2r-8hy5 (claude), 2026-12-21 03:58:27Z

# 14130CE80 — notify two members (slots 3 and 8), then push_back(item) onto the pointer array at +0x148

Best: candidate.cpp, 184 vs 182. push_back in the branchy form (`if (nIndex < nCount) *pDst = pData[nIndex];
else *pDst = value;`) gives the right tail. Left: the original copies the item param into rdi at entry (and keeps
the home spill for the aliasing index); ours reloads it from the home slot after the calls, so the value/index
registers swap (rsi/rdi). Tried: a value copy local (compiler folds it), a local whose address is taken (174).
