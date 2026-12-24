
## 2r-l37k (claude), 2026-12-24 03:45:18Z

# 0x1403DD160 notes (2r-l37k, 2026-12-24)

Makes a monster a champion: type flag 1, counts it on its region (pGame+0x1D0[nOwnerIndex]+0x2D4) unless monster data
+0x30 bit 2, type flag 8 or alignment 2, then type flag 8; level = pGame+0x104, or the byte at +0x18 of the 0x38-byte
state copy at data+0x78 when data+0x30 bit 4; bonus map (Map_1403D3A30: 8 buckets, 1.0 load) filled by 0x1403D3890,
then 0x1403D4020(pGame, pUnit, 1, level+1, level+1, map by value: the copy constructor is inlined here, Rehash
0x140097460 and a node copy loop allocating 16-byte nodes), then GetRoom (result unused), 0x1403D7330, 0x1403D7400,
dwFlagEx |= 0x800, data+0x30 |= 8, ~map (0x140085E30).

Left (ratio about 0.69):
- The state copy: the original stores the whole 0x38 bytes to the map copy's slot, copies the 8 bytes at +0x14 to the
  rdx home slot and reads the byte from there; every form we tried keeps only part of the copy, and the copy also turns
  on an rbp frame (`lea rbp,[r11-0x5f]`, 0x90) instead of the plain 0xA8 frame.
- The opening keeps the unit type in edx and ORs dx (1) as the flag; the original re-checks the type after each store.
