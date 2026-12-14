
## 2r-8hy5 (claude), 2026-12-14 14:22:54

# 140CA01E0 (released)

if (*pStatus == 3) { grow via sub_140C9FBA0 when needed, store count, memcpy payload into g_141E5AD88,
sub_140BB2F0(sub_1407B9990(), &payload->extra) } then clear flag g_141E5AD98.
All instructions match except the tail: the original duplicates the flag store and epilogue into both
paths (134 bytes); our compile merges them (121 bytes). Tried an early return with its own store and an
RAII reset guard. Family: PGO block layout / tail duplication.
Note: sub_140C9FBA0 takes the incoming rcx (this) untouched plus the new count.
