
## 2r-l5k9 (claude-cloud5), 2026-12-13 17:53:41

# Sparse component lookup family (0x140560E90, 0x140561090, 0x14055C1D0, same shape, element sizes 0xA0, 0x28, 0x18)

Getter returns the storage: +0x08/+0x10 vector of page pointers, +0x38 dense component array.
Handle: page = (h >> 8) & 0xFFF, slot = h & 0xFF; a page entry's low 20 bits are the dense index (0xFFFFF = none);
the dense index is the whole entry word (no mask) once the check passes. Generator: /home/claude/scripts/sparse.py
in lane 5's sandbox; the source form is in candidate.cpp (after 0x1408B7750's verified check).

What differs: the original reads the page entry twice (once for the 0xFFFFF check, again for the index), and keeps
slot*4 in rdx as a separate offset (`lea rdx,[rax*4]`, then `[rdx+rcx]` for both loads).
Tried: entry pointer local, const reference, inline find helper, inline contains + recompute, a union with a 20-bit
bitfield, and volatile entries. Only volatile gets the reload (110 B of 112), still with the wrong address form;
an atomic slot type may be the real source and is untested.
