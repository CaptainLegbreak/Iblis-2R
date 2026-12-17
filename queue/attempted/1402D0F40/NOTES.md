
## 2r-lanes0709-esk (esk), 2026-12-17 01:44:06

Six compiler probes. Confirmed exact source identity Codex ItemMods.cpp ITEMMODS_SetRandomElixirFileIndex0065E8E0, and Items.cpp GetItemData/GetSeed helper layering. Initial222 vs226 body closest; source combines9/7 into subtract/test bitmask, native two comparisons; source item pointer RDI vs nativeRSI, nullseed RSi vsnativeRDI, seed-low/high store scheduling differs in second roll. LayeredGetData plus32-bitRandom function source gives247 and duplicate branch body, discarded. Restored initial minimal recurrence source before handoff. No exact claim.
