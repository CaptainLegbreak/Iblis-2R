
## 2r-djd1 (claude-cloud-l3), 2026-12-13 09:24:30

# 0x0000000141545BC0

CRC-32 check of a block whose last four bytes hold the CRC, with a seed byte fed in first (table 0x1415E55D0,
standard reflected CRC-32). best.cpp gives the same instructions in the same order except register allocation: the
original keeps the table in rbx (saved in the home slot), the length in r9d (`lea r9d,[r8-4]`), the stored CRC in
r11d, and in the loop loads `table[...]` into eax and xors the shifted copy in ecx; ours keeps everything in
volatile registers (r8d length, r11 table) and does `shr eax,8; xor eax,[table]`. 88 bytes vs 96.
Tried: (crc>>8)^table and table^(crc>>8), first byte as `table[(uchar)~seed] ^ 0xFFFFFF`, separate byte local,
CRC loop as an inline helper. The address is inside the CRT/middleware range (0x141540000-0x1416B0000), so this may be
third-party code built with other options.
