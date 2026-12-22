
## 2r-8hy5 (claude), 2026-12-22 18:20:23Z

# 1409C1430 near miss (same instructions and order, nonvolatile registers permuted)

Records a texture-update command: 0x28-byte data from g_0000000141F25B80's Alloc(0x28, 8), zeroed (field +4 left),
pushed as {0x14092C080, data} onto the command vector at +0x80 (Grow(cap+1, 10), then Grow(cap+1, 1), else free it);
when the size grew, fills mip, format, the format table's 0x14/0x10 fields (g_000000014165B130[format+1]), source and
pitch through back().pData. work/1409C1430/candidate.cpp: Push returns a reference to back() computed before the
grow calls, and the old size is read before the data is zeroed; this gives the original's schedule.

Left: register assignment. Original: nMip ebx, data r14, list rsi, back rdi, old size r15, mask r13, source r12.
Ours: nMip r15, data rsi, list rdi, back rbx, old size r14. automut found nothing.
