
## 2r-l7c7 (claude-cloud7), 2026-12-20 02:44:34

# 0x1400B96B0

Not attempted: 888-byte D2R game routine with three inlined seed rolls (1/25 chance, then 1/3 for a type-1 unit in mode 3), a stat lookup (0x14020E7C0, stat 0x8C) overriding the count, a record via 0x140067150 with a byte at +0x11D, then a loop over random directions (0..7) around the unit using UNITS_GetRoom, 0x140236A20 and the collision check 0x140263330. No Codex twin; needs a full read.
