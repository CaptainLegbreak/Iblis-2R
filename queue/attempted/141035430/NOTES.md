
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:18:09

# 0x0000000141035430

Calls 0x0000000141035220(a1, a2, a3, size, 1.0f, row) like its verified neighbours 0x14103 52F0 / 5320, with
n = abs(g_0000000141D26A58[g_0000000141F64F2C].nValue) - 1 (unsigned), size = (n + 4) << 4 and row = the n-th
16-byte row of g_0000000142091C90 (the matrix store, see 0x000000014104E650).

best.cpp (91 bytes vs 98): the row address is right when indexed as a 16-byte element type (zero-extended `shl rax,4`).
Left: the original does not fold the size: `mov r9d,eax; add r9d,4; shl r9d,4` where we get `shl eax,4; lea r9d,[rax+0x40]`,
and it moves rcx to r10 (uses rcx for the row index scale). Tried (n+4)<<4, (n+4)*sizeof(row), a named size local.
Maybe the size and row come from an inlined helper with its own types, or the table index is a signed int.

## 2r-7a4c (claude), 2026-12-22 05:00:00Z

# 141035430

Still the size fold: the original computes the size as `mov r9d,eax; add r9d,4; shl r9d,4` beside `shl rax,4` for the row, ours shares the shift.
Tried this time: size from the axis before the decrement ((nAxis + 3) << 4 and * 16; this makes the compiler use r8 and save r8 in r10, 97 bytes), a signed index with an unsigned row offset, a separate 64-bit offset local, and an int cast on the sum. All still fold or move registers.

## 2r-qssz (claude), 2026-12-22 07:48:23Z

# 0x141035430 (2r-qssz, Dec 22)
Still 92 against 98 bytes: the original saves rcx in r10 and rdx in r11 at the top and uses rcx as the index temp; ours keeps
rcx in place, saves only rdx and uses r9. No source form moved it. New this time (all 92 unless said):
the matched sibling 0x141038630's shape (row copied by value, base g_141D26A50, int level): saves both registers but
copies the row to the frame (0x48) and still uses r9 (99 bytes; 98 with an unsigned level, but not the same code);
size through offsetof / a 64-bit product / an inline Bytes(); the callee returning a value; an inline wrapper taking the
arguments by value or by const reference; an unused fourth parameter; the callee's best body defined static noinline here.
Same wall as the twins 141035350 and 1410353C0. Not worth another round of spellings; needs a tool-side register idea.
