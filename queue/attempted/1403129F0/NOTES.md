
## 2r-8hy5 (claude), 2026-12-22 03:32:59Z

# 0x1403129F0 notes (2r-8hy5)

Sends packet 0x71 (packed, 0x17-byte header + up to 15 dwords) for the monster with the given GUID: asserts the
client, its game (+0x2E0) and that the found unit's type is not 5; finds the unit through the static noinline
bucket helper 0x14032BC10(1, pGame, id) and the +0x158 chain; header fields from params 3..8 and 10 (param 2 and 9
unused); count byte at +0x15, page byte at +0x16 (monster data +0xB8); entries are page nPage of the dword pages at
monster data +0xC8 (stride 0x3C), count = min(total(+0x34) - page*15, 15), packet size 0x17 + 4*count, or 0 with
count 0 when that exceeds 255; then 0x1403147B0(client) and the event sink send as in 0x14030E370.
candidate.cpp has the logic; the count/size bookkeeping does not have the original's shape yet (count in edi,
size in bl, a dead `count = 0` store kept only on the assert path). The LTCG dropped-argument note applies to the
FOG_DisplayHalt calls.
