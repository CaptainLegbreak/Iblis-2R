
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:24:14

# 0x140B1C3B0 notes (2r-l4k9)

Storm file-name hash (hash type 3, seeds 0x7FED7FED / 0xEEEEEEEE, table from sub_0000000140B1EF60, upper-case via g_00000001416A5EF0).
Logic is understood; codegen is not. Best is 120 B vs the original's 101 B.

Tried: StormLib order (124), offset pointer pCryptTable+0x300 (120), 2D [0x100] table (120),
64-bit char (121), Codex HashString shape (124), offset pointer Codex shape (120),
for-loop with char read at the end (121), const table (120), seed2 initialised before the null check (121).

The original keeps the table pointer in rax, the char in ecx and seed2 in edx with a rotated loop;
ours copies the table to r9 and loads the next char into eax. Likely needs a different loop form
or an inline helper shared with the other hash types.
