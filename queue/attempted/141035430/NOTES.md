
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:18:09

# 0x0000000141035430

Calls 0x0000000141035220(a1, a2, a3, size, 1.0f, row) like its verified neighbours 0x14103 52F0 / 5320, with
n = abs(g_0000000141D26A58[g_0000000141F64F2C].nValue) - 1 (unsigned), size = (n + 4) << 4 and row = the n-th
16-byte row of g_0000000142091C90 (the matrix store, see 0x000000014104E650).

best.cpp (91 bytes vs 98): the row address is right when indexed as a 16-byte element type (zero-extended `shl rax,4`).
Left: the original does not fold the size: `mov r9d,eax; add r9d,4; shl r9d,4` where we get `shl eax,4; lea r9d,[rax+0x40]`,
and it moves rcx to r10 (uses rcx for the row index scale). Tried (n+4)<<4, (n+4)*sizeof(row), a named size local.
Maybe the size and row come from an inlined helper with its own types, or the table index is a signed int.
