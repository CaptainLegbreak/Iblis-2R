
## 2r-gg31 (claude), 2026-12-12 22:17:00

LTCG: the original keeps the owner in r8 (volatile) across the call to 0x140A6CFB0 and stores the result through it
afterwards, with no frame register; per-unit MSVC must save it in rbx (push rbx), 55 vs 53 bytes. Source shape is
right: `int n = 0; if (h.pImpl && h.pImpl->pData) n = f(&h, 0); h.nCount(+0x14 of owner) = n; return n;`.
