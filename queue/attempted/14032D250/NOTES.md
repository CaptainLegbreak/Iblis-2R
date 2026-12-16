
## 2r-f12o (claude), 2026-12-16 14:15:47

# 0x14032D250 (2r-f12o)

Shape is solved: inventory = GetPlayerData(pUnit) (0x14027D6D0); return unless non-null and signature 0x1020304;
walk from +0x10 with `pCurrent = sub_14028A4F0(pItem)` (the callee really is passed pItem every iteration, rcx = rbx),
asserting `pItem != pCurrent`; then assert `pItem != pInventory->+0x40` when that is non-null. Every instruction
matches in kind and order.

Blocker: LTCG interprocedural register allocation. The original keeps the inventory pointer in volatile rdx across
the call to 0x14028A4F0 (the linker knew that leaf does not touch rdx) and saves only rbx (push rbx, sub rsp 0x20).
A standalone unit must keep it in a non-volatile (rdi), adding the rdi save/restore: ours 153 B vs 148 B after the
LTCG assert-arg removal. Tried: cursor item as a local and read inline (same code). Same family as
docs/MATCHING_LESSONS.md "value kept in r10/r11 across a call" (0x140BF9DB0): not reproducible per unit.
