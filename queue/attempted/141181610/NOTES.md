
## 2r-8hy5 (claude), 2026-12-13 23:35:03

# 0x141181610
`for (long long i = nCount(0x30) - 1; i >= 0; --i) if (!ppEntries(0x28)[i]->Check() /*slot 0x20*/) return false; return true;`
Body matches byte for byte; only the prologue differs: the original saves rbx at [rsp+0x10], ours at [rsp+8]
(also with a second unused parameter).
