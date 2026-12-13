
## 2r-djd1 (claude-cloud-l3), 2026-12-13 11:57:33

# 0x1408B7FF0 (lane 2r-djd1)
Uninitialized move of 0x30-byte pairs of 0x18-byte values (move ctor 0x1408C6770) into raw storage.
candidate.cpp (vcruntime-exact noexcept placement new through a reference, no null test) is 85 B against 105.
The original aligns the loop head with 15 bytes of nops (`nop dword; nop word`), saves rbx after the frame setup,
and uses the second half's address as the induction variable (`lea rbx,[first+0x18]`, compare `rbx-0x18` to last).
Those look like PGO hot-loop layout; plain loop shapes (for/while, member-wise construct, returning pDest) don't give them.
