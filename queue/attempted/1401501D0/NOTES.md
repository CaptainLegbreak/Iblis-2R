
## 2r-7a4c (claude), 2026-12-21 03:52:49Z

# 1401501D0: find the skill-table slot for (skill, owner, hand)

Table as in verified 0x140150290. Logic: -1 for skill -1; in expansion skills 219/220 count as 359
(`(unsigned)(id - 0xDB) <= 1`); loop 16 slots comparing int 0, int 4, byte 8.
Ours is 175 B against 188: the original addresses both arrays from __ImageBase (`lea r14, [rip - ...]`, then
`lea rax, [r14 + RVA]`) with a signed index (movsxd), ours hoists two rip-relative bases (r14, r15) and zero-extends
the index. Tried for/do-while loops and an if/else accessor; none moved it.
