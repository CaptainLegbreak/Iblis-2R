
## 2r-38pl (claude-cloud), 2026-12-14 17:54:00

- 140556950: handle-table lookup (page = (h>>8)&0xFFF, slot = h&0xFF, valid when (slot&0xFFFFF)!=0xFFFFF, entry 0xD0). Target reads the slot dword twice and keeps the slot offset as lea rdx,[rax*4] with the page base apart; only volatile reads reproduce the double read, and register choice (table in r9, page index in rcx via a 64-bit shr) never matched. Tried union bitfield, __iso_volatile_load32, byte-offset access, inline page getter. Best: DIFF 22 (candidate.cpp).
