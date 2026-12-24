
## 2r-cl07 (claude), 2026-12-22 10:24:30Z

# 0x14100A7A0 (254 bytes)

Open-addressing hash find: returns (in the out handle) the slot index whose key matches, or the invalid handle g_0000000141C48F60. Hashes the key string with 0x1407762A0, probes linearly with a growing step (mask = size - 1, 16-byte slots), compares with 0x140774530 and stops at an empty slot (g_0000000141C49198).

Not attempted: the probe index and the slot offset stay in r10d/r11 across the calls to the open 0x140774530 (volatile registers, cross-module register knowledge). Match 0x140774530 first.
