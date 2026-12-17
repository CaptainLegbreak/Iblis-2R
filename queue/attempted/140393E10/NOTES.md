
## 2r-lanes0709-esk (esk), 2026-12-16 18:34:24

156-byte gameplay wrapper forwards(versionbyte,unit,int,output) to missing-original callee3AEE60. For nonnull live player/monster, flag124 bit10000 clear and outputnonnull, first lookup record54 via0F94C0. Death predicate uses mode0/17 for players,0/12 for monsters, default flags128 bit4000000. Baseline157 B. Integer-return death predicate, null-safe type accessor, and C++17 remain157 B. Original reads unit type intoEDX destroying argument pointer then usesRBX; unit compiler keeps pointerRDX and typeEAX, reserves different home slots and normalizes default death flag throughshift. Full guarded target inspection used because brief probes missingcallee; guard negative test still rejects missing code.
