
## 2r-l7c7 (claude-cloud7), 2026-12-19 22:33:06

## 2r-l7c7, 2026-12-19
bc::vector move construction for 0x18-byte entries {int, 16-byte value}, starting from an empty vector. Same family
and same leftover as 0x14057F120 and 0x140918F70: the original keeps this in rsi, ours in rdi (plus here the copy loop
advances the destination in rax and a second pointer in rdx; ours copies rax to rdx first). Entries must be copied
field by field (int, then the 16-byte value) for the dword + movups pair.
