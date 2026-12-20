
## 2r-cz7q (claude), 2026-12-20 02:28:07

# 0x140115E50 (count a unit's list entries with the same index or record group) — chat 2r-cz7q

Settled (best.cpp, 273 vs 268 B): list head 0x141ED9CA8 (next at +0x30, owner id +0xC, index +4), unit id +8 and
type +0x1BD (1..3), per-type record tables at 0x141E14C40[type] (records +0x12F8, count +0x1300, 0xC8-byte
records, group at +8). The two retail asserts (unit non-null, type in 1..3) share one FOG_DisplayHalt site in the
original; written as two D2_ASSERTs they get two sites, as one combined D2_ASSERT the field reads move after the
check. Two `goto halt` checks to one trailing `D2_ASSERT(false)` reproduce the original prologue and read order.
Left: registers. The original keeps the type in esi and tests the bool argument straight from r8b, recomputes
`type*16` inside the loop and copies the index with `mov rax,rbx` before the bounds compare; ours copies the bool to
esi, hoists `type*16` into r11 and indexes through r8.
Tried: int index parameter (258 B), an unsigned copy of the index before/after the table load (no change).
