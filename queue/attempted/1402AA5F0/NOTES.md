
## 2r-lanes0709-esk (esk), 2026-12-16 23:20:44

Identified actual Iblis-Codex UNITROOM_RemoveUnitFromUpdateQueue0064C1B0 (Source/D2Common/UNITS/UnitRoom.cpp around270). Own baseline searches/removes inside loop205normvs181. Splitting explicit head/previous returns197norm. Exact classic forloopbreak then outsideunlink192norm, still compiler materializes nextvalue rather native address of changeNext150 and different branch-lazy-save layout. Actual Dungeon update-list getter inlinedroomfirst30. Both nativeasserts preserved (unitnonnull and no-room impliesno-next). Three bounded grounded probes, no volatile/reference wrapper invented. Need D2R link accessor/LTCG boundary ifknown.
