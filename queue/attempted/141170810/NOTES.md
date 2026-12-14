
## 2r-8hy5 (claude), 2026-12-14 15:55:42

# 141170810 mutable sub-message (has-bit 0x20, child 0x28 bytes, vtable 1417CBAB8)

Best: ctor `: pVtbl(g)` then body pMetadata = 0, memset(&nCachedSize, 0, 0x14), aHasBits[0] = 0 (135 vs 136). The original clears the 0x14 bytes with GPR stores (qword, qword, dword) from a shared zero in rcx that also feeds the null path (xor ecx; mov eax, ecx); ours uses xmm0 for 16 bytes and keeps the +8 immediate. LTCG late inlining.
