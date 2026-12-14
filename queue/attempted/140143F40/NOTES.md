
## 2r-8hy5 (claude), 2026-12-14 16:00:07

# 140143F40 monster stats flag check (template queue/matched/1402994D0)

Everything matches except the last test: the original reads the stats flag with
`movzx eax, byte [rax+4]; and al, 1; je` (2 bytes longer), ours with `test byte [rax+4], 1`.
Plain mask, bool bitfield, unsigned char bitfield, inline bool getter all give `test`; a ternary on
the flags gives 141 bytes. Needs MonsterData at Unit+0x10 (typeFlags +0x1A bit 2, superUniqueId +0x2A).
Release: final flag test shape not found (likely LTCG late inlining of the stats getter).
