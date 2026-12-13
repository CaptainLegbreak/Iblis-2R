
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:57:50

# 0x14076CBA0

Validates a 64-bit handle {int nIndex; u16 nSerial; u16 nPool} and releases its slot: pool = g_1419966F8[nPool] for nPool < 0x800; the pool must exist, have +0x4CC clear, and 0 <= nIndex < +0x604; the slot (pool->+0x5F8, 0x1C0 bytes each) must have +0x000 == nIndex and +0x198 == nSerial; then tail-calls sub_140768E90(pool, nIndex).

Logic settled; three shape details differ (107 vs 110):
- Retail compares `cmp dx, ax; jbe` (0x800 on the left). Writing `if (0x800 > nPool)` reproduces it.
- Retail loads +0x4CC into eax and tests it. Declaring the field `volatile int` reproduces it, but nothing shows it is volatile, so this source leaves it plain.
- Retail holds the slot pointer in r9 rather than rdx (2 bytes of REX).
