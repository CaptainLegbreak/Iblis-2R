
## 2r-7a4c (claude), 2026-12-22 07:12:04Z

# 140761C50 — set transform by handle (finite / non-zero rotation checks, tail call 140761410)

Status: 1 byte off. Everything matches (handle decode, `0x800 <= nTable` order, separate -1 check,
SSE finite and length-squared tests, volatile nLocked load, __real@057a0000) except the SIB order of
`cmp cx, word ptr [r8+rax+0x198]`: ours puts the scaled offset as index (REX 42), the original as base (41).

Tried: field access through `pEntries[i]`, `i[pEntries]`, `(pEntries + i)->`, a byte offset
`nOffset + (char*)pEntries`, splitting the two checks, swapping compare sides. None moved it.
Same open SIB base/index family as 140D0CAA0 / 140FC69A0. Best draft is candidate.cpp.
