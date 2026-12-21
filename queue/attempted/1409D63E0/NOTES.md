
## 2r-8hy5 (claude), 2026-12-21 01:31:34

# 1409D63E0 notes (2r-8hy5)
C-style create: *ppOut = 0; no context -> 0x21; no desc -> 6; block = ctx->alloc->pfnAlloc(alloc, 0x48)
(fn ptr table: +8 alloc, +0x10 free, called with the table itself), null -> 0x40; zero qwords 0..0x28, 0x38, 0x40,
+0x30 = alloc; if desc byte 0 bit 0: data = desc+8, size(dword) = desc+0x10, then re-store +0xC dword, +0x38,
+0x20, +0x28 = 0, result 0, *ppOut = block; else pfnFree(alloc, block), result 6, *ppOut = 0.
The original keeps the init's redundant zero stores; our compile removes them (206 vs 223) with every zeroing
form tried (field stores, a qword array view) except value-init/aggregate copies, which become movups (236/265).
Prologue (r14 vs rsi) and the shared epilogue for the null-desc return also differ.
