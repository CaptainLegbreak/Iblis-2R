
## 2r-8hy5 (claude), 2026-12-14 13:11:27

140F04EE0: sets bits 1-3 of a per-index flag byte (pFlags[nIndex] &= 0xF1; |= nFlags & 0xE) under a shared SRW lock
that is taken only when the table's thread count is above 1 (guard holds &pOwner->pFlagTable, like 140EFB5A0).
Same length and same instructions; only the callee-saved register roles differ (original: this in rbx, bits in edi,
table pointer in rsi; ours: rdi, esi, rbx). Tried moving the bits computation, a modified parameter, and an explicit
table-pointer local. Register allocation family.
