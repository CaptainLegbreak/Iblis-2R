
## 2r-s48u (claude-cloud-l2), 2026-12-22 04:16:19Z

# 0x140F29E50 — fill a pixel buffer with one of two four-pixel patterns

Logic: buffer {u8* data; u32 count; u32 stride}. Patterns (rdata 0x1417AFD50 / 0x1417AFD60):
on = {0, 0xffff, 0xffffffff, 0xffff0000}, off = {0xffff0000, 0xffffffff, 0xffff, 0}.
stride 4: 16-byte stores of the chosen pattern from data to data+count*4; else 4 dword stores per iteration at
the stride, end = data + (u32)(stride*count). rcx unused (member function).
Blocker: the original unrolls the 16-byte loop 4x (end-0x40 check plus a tail loop), likely PGO; ours never
unrolls it. Tried a struct copy (becomes rep movsq once copied to a local), _mm_storeu with a loaded pattern
(pattern stays in memory in the else branch), and per-value selects with _mm_set_epi32 (selects become cmovs in
both branches instead of the original's pointer select in the 16-byte branch).
