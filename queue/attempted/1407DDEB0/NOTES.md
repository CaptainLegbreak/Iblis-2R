
## 2r-cz7q (claude), 2026-12-20 13:18:34

Frees and clears the buffers at +0x28, +0x30, +0x38, +0x48 (then +0x50 = 0), +0x40 through the default allocator
(g_141F2E780, installed lazily as in verified 0x1407E2A20). Best source: an inline FreeAndClear(void*&) that copies
the pointer first, gets the allocator, frees, then nulls - the first buffer matches exactly. Remaining: scheduling of
each later step; the original reloads the allocator, then loads the next pointer, then stores the previous null
(ours stores the null first). C++17 and nullptr made no difference. The +0x48/+0x50 pair suggests a small container
there; the member types are probably what decides the order.
