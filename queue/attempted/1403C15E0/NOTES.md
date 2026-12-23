
## 2r-l36k (claude), 2026-12-23 21:43:08Z

# 0x1403C15E0 D2GAME_NPC_Repair (chat 2r-l36k)

candidate.cpp (logged, from best.cpp r3) is about 50 instructions off; built from the verified 0x1403C0920
(GoldGuard on pPlayer, SendGold by reference, SUNITNPC_GetTableEntry, sub_140377260 bucket walk).

What the D2R function is (args: pGame, pPlayer, pNpc, nItemGUID, pContext, nCost):
- SUNIT_IsDead(pPlayer) || STATES_CheckState(pPlayer, 54) -> fail; cursor item held -> fail; npc table row byte +2 (repair).
- nItemGUID == -1: repair all; nCost must equal ITEMS_GetAllRepairCosts(.., null); gold+stash check (bChanged=false
  after reading both); SpendGold asserted; second GetAllRepairCosts with the callback 0x1403BBB50; SendGold(2,-1,1).
- else nCost == 0 -> SendGold(12); sub_140321BF0(pPlayer, pContext, 0, &nItemGUID, 0, 1, 0, false) must be true;
  the original keeps a copy of nItemGUID taken at entry (ebx) for the lookup after that call.
- item: IsRepairable, max durability (0x140256330), durability stat 72 (each >= 0, dur <= max); Codex's
  stackable/throwable/quantity test without the ethereal check; gold/stash overflow test; cost from 0x140270D30 (mode 3).
- gold+stash >= cost: cost must equal nCost, SpendGold(nCost), 0x1403BBB50, SendGold(2). else partial: nCost == gold,
  not flag 0x100, (cost<<10)/(max-dur) 64-bit, SpendGold(nCost), client fetched before SetUnitStat(72).

Helpful: each exit as `return 0/1` in the guard scope (not goto done): 225 -> 97 diff lines. nullptr for SpendGold's
dropped first arg. ItemType as `int n = -1; if (rec) n = rec->wType;` after the call.

Left: (1) original keeps the repair-all SendGold(2) as its own copy and lays out full-repair, then a SendGold(2)
shared with the partial path (partial jumps back into it), then partial; ours merges all three into the repair-all
copy. Tried goto labels, if/else with a common tail, order swaps, by-value SendGold: all worse. (2) Throwable: the
original computes `rec ? rec->nThrowable : 0` into eax then tests (branchy); ours folds into `cmp byte`. (3) r8d vs
ecx for the unit type in the dead check. One 300 s walk.py run found nothing.
