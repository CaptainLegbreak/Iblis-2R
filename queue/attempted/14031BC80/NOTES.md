
## 2r-l35k (claude), 2026-12-23 21:41:23Z

# 0x14031BC80 ITEMMODE_RecalcEquippedItemStates (2r-l35k)
D2R reworked Codex's function: charms in the inventory first (page 1), then every body-loc item 1..10 is taken off
(flag 0x4000 set, 0x288930, 0x318EA0 when its mode is 1) with no requirement check, then two passes put them back
(the first skips a weapon in slots 4/5 that is not the main one from 0x286B70, the second asks 0x289C30), with the
set items (quality 5) refreshed inside the same loop, then 0x31B860, unusable skills removed (stats 0x6B and 0x61
keyed by the skill id), 0x3640F0, the game's pending skill events at +0x19268 replayed and cleared, 0x2AA2B0, flags,
and packet 0x35D800 to the player's or the merc owner's client when bRefresh.
best.cpp has the same prologue, spills and frame as the original (pGame spilled at +0x38, the main weapon at +0x48)
once the passes are written `for (bool bSecondPass = false;; bSecondPass = true) { ...; if (bSecondPass) break; }`
and INVENTORY_GetItemFromBodyLoc takes an int with `< 0 || > 12`. Structure is 96% the same; what is left:
the original toggles the pass with `xor r12d,1; jne` and keeps bChanged in r13 (ours: bool in r13b, bChanged r12);
it reloads pItem->pItemData before each flag test (we keep it in rcx); the skill id is loaded movsx and zero-extended
for the stat key (`movzx edx,si; add edx,0x6b0000`), ours loads movzx and uses lea; a few reloads of pGame from its
stack slot in the set loop and the skill loop.
