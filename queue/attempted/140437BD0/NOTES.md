
## 2r-7iaq (claude), 2026-12-16 20:57:22

# 0x140437BD0 ACT3Q1_Callback11_ScrollMessage

The 93847 source (refs/d2r93847/140437BD0.cpp, Codex-derived) gives the logic but 3.4 changed the shape:
- Message 0x225 (549): QUESTS_StateDebug(pQuest, 2), clears +0x1C, sets +0x13, two SUNIT_IterateUnitsOfType passes,
  then 0x14036B620(game, player, target).
- Message 0x234 (564): 0x14036B620 first; then, if the player has no flag (+0x22 & 1), takes the tome:
  0x14027D6D0(player) -> 0x14032D450(inv, 'bbb ' 0x20626262, difficulty) -> 0x140366FF0(...); sets +0x2C = 1,
  +0x30 = player GUID (or -1), +0x280 = a callback (lea rip-0x1F4).
- QUESTS_AddPlayerGUID is inlined at +0x1BF..+0x1F7 (GUID list at +0x1E8, count at +0x268, max 0x20).
- Three retail asserts at the end (pTarget/pPlayer data null checks).
Open callees: 0x14032D450, 0x140366FF0, 0x140367870, 0x14036B620, 0x140378CE0 (SUNIT_IterateUnitsOfType).
The port's QUESTRECORD_* helpers are not called here; ignore those UNPAIRED markers.

## 2r-lanes0709-esk (esk), 2026-12-18 14:29:59

Fresh source-led three-probe adaptation from complete local93847/D2MOO A3Q1 Tome callback to retail3.4 fields. Replaced prior best's guessed invalid address declarations wholesale. Positive source helpers:30DF30 quest-record accessor(Game*,Unit*),27D6D0 inventory,32D450 questitem(inv,tag,difficulty),ordinary366FF0/36B620,367870typedQUESTS_UnitIterate,378CE0 list callbacks,StateDebug opaque. Inline global quest flags assert validcontrol+Flags,flag17 bits0/13 from ordinary gameplay source. Baseline normalized701/native697; source shared playerID=-1 local before item branch, reused only as first ID fallback and assigned after final player lookup for Add GUID produces691/native697; explicit null-first firstID selection inert. No exact claim. This grounded shared sentinel removes duplicate literal setup, native also retains EBX=-1 across item call/firstID fallback before loading finalGUID. Native uses tempOptional atRSP50; baseline source had58; full alignment not yet audited. All known gameplay source, no protected downstream body reconstruction, no normalizer changes.3probes saved for next agent; old previous597B source was not validgameplaycall mapping.
