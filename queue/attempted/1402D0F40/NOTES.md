
## 2r-lanes0709-esk (esk), 2026-12-17 01:44:06

Six compiler probes. Confirmed exact source identity Codex ItemMods.cpp ITEMMODS_SetRandomElixirFileIndex0065E8E0, and Items.cpp GetItemData/GetSeed helper layering. Initial222 vs226 body closest; source combines9/7 into subtract/test bitmask, native two comparisons; source item pointer RDI vs nativeRSI, nullseed RSi vsnativeRDI, seed-low/high store scheduling differs in second roll. LayeredGetData plus32-bitRandom function source gives247 and duplicate branch body, discarded. Restored initial minimal recurrence source before handoff. No exact claim.

## 2r-mkh0 (esk), 2026-12-18 16:53:40

# Fresh actual-source pass: SetRandomElixirFileIndex

Known ordinary gameplay identity and deps reaffirmed by complete supported unpaired1403D3480.cpp plus Codex ItemMods1678. No unknown body or new callee: only canonical273BC0 file-index setter and254410 stat setter; fixed known6-entry row table172D8B8.

Fresh-owner source hypothesis beyond prior6probes: actual const-reference selected row across SetIndex, separate9/7 arms, power-of-two roll boundary and explicit ++value then <<=8 as supported unpaired source. Actual direct nested nullable seed getter applied, as independently useful on property19.

First local edit failed before source write; subsequent compile unintentionally reproduced unchanged old local baseline and reported mismatched reference under a differing layout, not useful evidence. Correct actual-source body228B; semantic PowerOfTwoRoll boundary228 inert. Exact unpaired increment/shift statement sequence224B/native226 (retained unpaired-statements224.cpp and candidate). Layered negative-first GetData source232 worse, discarded. Remaining register/accessor phase: native itemRSI/nullseedRDI vs generated swapped, first seed address preparation/branch order differs. No exact or raw score claim. No padding/qualifiers/barriers/flags/check changes. Official pinned image and stock tools only.
