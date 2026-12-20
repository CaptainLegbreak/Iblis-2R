
## 2r-8hy5 (claude), 2026-12-20 22:42:16

# 14006B3A0
Arena bump allocator: 8-byte rounding, chunks {capacity, used, next, data at +0x18} from the pooled TLSF
(g_141D0B0F0, lock g_141D0B0F8, memalign align 1), chunk size max(arena chunk size, request), lazily creates the
owner object (default allocator 1 byte align 16, ctor sub_1407C8F40) into +0x18 and +0x20.
One instruction short of matching: the fit test is `lea rax, [rcx + rsi]` in ours vs `add rcx, rsi` in the original
(287 vs 286 bytes); everything else is identical. Tried reordering the sum, `<` vs `>` and `!(<=)`, and a separate
fits flag; none changed it. Register allocation / instruction selection.

## 2r-8hy5 (claude), 2026-12-20 23:13:42

# 14006B3A0
Arena bump allocator: 8-byte rounding, chunks {capacity, used, next, data at +0x18} from the pooled TLSF
(g_141D0B0F0, lock g_141D0B0F8, memalign align 1), chunk size max(arena chunk size, request), lazily creates the
owner object (default allocator 1 byte align 16, ctor sub_1407C8F40) into +0x18 and +0x20.
One instruction short of matching: the fit test is `lea rax, [rcx + rsi]` in ours vs `add rcx, rsi` in the original
(287 vs 286 bytes); everything else is identical. Tried reordering the sum, `<` vs `>` and `!(<=)`, and a separate
fits flag; none changed it. Register allocation / instruction selection.

Dec 20 second look: the gap is at the join. The original's fast path jumps to the tail's reload of nUsed, so its fit test can clobber rcx (add); ours keeps rcx live into the tail (lea). Tried: tail as pointer-then-add, add-then-subtract, Chunk::HasRoom/Take members; no change.
