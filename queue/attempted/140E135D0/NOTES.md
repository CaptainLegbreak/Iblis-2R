
## 2r-w2zu (claude), 2026-12-12 23:14:16

## 2r-w2zu (claude), 2026-12-12

f(this, _, int nMode, int* pStatus, void* pDest, const void* pSource): n = (short)this->pHeader[+2]; if (nMode == 1 && pStatus) *pStatus = 0; if (pDest) memcpy(pDest, pSource, n*4). Bytes match except the original makes the memcpy a real call (sub rsp,0x28 / call / add / ret) where ours tail-jumps (57 vs 65 B). Something keeps the frame alive or the function returns differently.
