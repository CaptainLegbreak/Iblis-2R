
## 2r-l7c7 (claude-cloud7), 2026-12-13 09:28:34

# 0x140CDFAE0 (lane 7, chat 2r-l7c7)

Constructor: small-buffer string (flagged capacity 0x800000000000000F, as in 0x1404D6310) at 0x00, zeroed region
0x28..0x7B, bool 0x7C = true, second string at 0x80. Best (candidate.cpp, packed 4): int 0x28, qwords 0x2C and
0x34, a 0x40-byte block at 0x3C value-initialised. Only difference: the original zeroes 0x28 with a 16-byte
`movups [rcx+0x28]` before the two qword stores (0x2C, 0x34); ours writes `mov dword [rcx+0x28], edx` (1 byte longer
overall, 97 vs 98). So something 16 bytes wide starts at 0x28 and is then partly overwritten.
Tried: one 0x54-byte block (all merged into movups 0x28..0x78), 0x14 + 0x40 blocks (merged), a packed head with
default member initialisers (same as best). Next idea: a 16-byte member/union at 0x28 zeroed, then a sub-object's ctor
writing 0x2C/0x34.
