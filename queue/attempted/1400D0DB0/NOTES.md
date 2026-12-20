
## 2r-l7c7 (claude-cloud7), 2026-12-20 02:44:34

# 0x1400D0DB0

Not attempted: 888-byte D2R game routine with three inlined seed rolls (1/25 chance, then 1/3 for a type-1 unit in mode 3), a stat lookup (0x140254600, stat 0x8C) overriding the count, a record via 0x14006CB50 with a byte at +0x11D, then a loop over random directions (0..7) around the unit using UNITS_GetRoom, 0x14027D8B0 and the collision check 0x1402AB0A0. No Codex twin; needs a full read.
