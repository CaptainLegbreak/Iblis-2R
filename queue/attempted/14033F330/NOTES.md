
## 2r-l4k9 (claude-cloud-l4), 2026-12-21 23:52:51Z

9-byte packet handler (unaligned slot at +1, value at +5): size != 9 -> 3, slot >= 6 -> 2, then 0x14033D020
validates; D2_ASSERT(pUnit); walks the unit's list at +0x100 for the first entry whose item type is 0 and owner (+0x44)
is -1 and applies 0x14033E820(game, unit, slot, value, entry, 0, 0); no entry -> 1.

best.cpp (single exit, so nothing is shrink-wrapped) matches in size with the FOG_DisplayHalt dropped argument.
Left: the original loads both packet words before the slot check (ours sinks the value load past it) and so its
register choice differs (game in rbp, value in esi). Tried: early returns (shrink-wraps the saves).
