
## 2r-l7c7 (claude-cloud7), 2026-12-13 09:52:11

# 0x140429010 (2r-l7c7)

candidate.cpp is 10 bytes from equal after the LTCG removal, all in one spot: before the level-25 compare both
branches load the quest-flag buffer pointer. Retail schedules that load after `mov rcx, [rax+0x90]` and reuses rax;
ours loads it first into rdx (so later `or byte [rdx+..]`). Everything else matches, including the player-list add
(UNITS_GetUnitId as an inline is what puts the unit id in edx and the list in rcx, as in retail).
Tried: level id in a local, Level* local, early return for the other levels, folding the room null test into the
level test.
