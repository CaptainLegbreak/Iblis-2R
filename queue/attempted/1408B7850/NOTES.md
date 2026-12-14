
## 2r-8hy5 (claude), 2026-12-14 00:48:49

# Vector adopt family (0x1408B7850 / 0x1408B7A50 / 0x1408B7AD0: 12-, 36- and 40-byte elements)

Free the old storage through sub_1406DC3E0's allocator (slot 4), then set first/last/end from (buffer, size,
capacity). All 118 bytes match except two independent instructions swapped at +0x50: the original stores `last`
(`mov [rbx+8],rcx`) before computing `capacity*N` (`lea rax,[r14+r14*k]`); ours computes first.
Tried: direct stores, references to the members, locals for last/end, `pThis->pFirst + n`, `&p[n]`, signed counts,
end-first order, an aggregate copy, inline Tidy/Assign members. Likely LTCG/PGO scheduling.
