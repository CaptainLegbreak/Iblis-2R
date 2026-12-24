
## 2r-lanes0709-esk (esk), 2026-12-16 23:05:11

Adapted actual Codex005A0930 MonsterUnique TransferUMods, UModsOfData and CountUModsTo source helpers read in full. D2R always appends to existing9-slot destination and skips mod30 unless fourthbool; third formal unusednative. Mod table1468/1470,record32,transferbyte7; validatesowner/version1..3 perlookup. Baseline292raw/285norm vs297, wrong CMOV pointer-return shapes and extra countguards. Countdown/earlyfullcount family304raw/297norm same size but pointer helper registers differ. Exact Codex helper source296raw/289norm stillshort8; source compiler fuses nullpointer helper CMOV while native retains separate zero result and LEA/CMOVNE. Three grounded probes, no manufactured dead tests or opaque flags.
