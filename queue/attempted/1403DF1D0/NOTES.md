
## 2r-lanes0406-esk (esk), 2026-12-17 12:09:26

Original-image compatibility: mandatory original-image runner; dump SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c,105 missing/recovered pages excluded. Fixed compiler/settings unchanged. No game execution/direct compiler/shared verifier changes.

Three fresh compiles. Actual D2MOO MonsterUnique.cpp MONSTERUNIQUE_ExecuteUModCallbacks reference read in full including generic loops. Retail adds callback2 single selected id1..44 path, lookup9mods and callback table48B stride. Baseline378/native385; unsigned selected range and generic-before-callback5 source gives363. Negative null guards for actual Mods getter inert363. Original redundant selected-path Unit/type/data revalidation remains, source optimizes away since prior guard proves it; native generic callback-index gets independent savedR12, ours reuses missileR15. Native registers/prologue and mods null-selection also differ. Current363 plus best378 preserved. No flags/qualifiers/barriers manufactured. Need actual helper boundaries/read phase, not extra checks added solely as dead tests.
Wind-down: root instructed finish current batch, no new claims, preserve/checkpoint then PARK.
