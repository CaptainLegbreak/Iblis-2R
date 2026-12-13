
## 2r-7a4c (claude), 2026-12-13 07:20:17

# Notes

Scalar deleting destructor (FH4 flagged): calls the member teardown, then on flag bit 0 frees `this`
through the lazily created default allocator (g_...F2E780 / g_...F2E6B8, as in 1410EC9D0).
All bytes match up to the allocator init, where the original interleaves
`lea rax,vt; mov [6B8],rax; lea rcx,6B8; mov [780],rcx` and ours hoists the second lea above the
first store. Tried a combined assignment, a reloaded global, a pointer local, an inline init helper and
two null-check shapes: same scheduling. Storing 780 first changes store order instead.
