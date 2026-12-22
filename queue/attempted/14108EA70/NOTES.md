
## 2r-cl07 (claude), 2026-12-22 10:24:30Z

# 0x14108EA70 (254 bytes)

Open-addressing hash find: returns (in the out handle) the slot index whose key matches, or the invalid handle g_0000000141D38140. Hashes the key string with 0x1407E73C0, probes linearly with a growing step (mask = size - 1, 16-byte slots), compares with 0x1407E5650 and stops at an empty slot (g_0000000141D38378).

Not attempted: the probe index and the slot offset stay in r10d/r11 across the calls to the open 0x1407E5650 (volatile registers, cross-module register knowledge). Match 0x1407E5650 first.
