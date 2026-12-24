
## 2r-lanes0709-esk (esk), 2026-12-17 03:32:59

Formula context8 unit, flag44 selects random inclusive min/max (ifmin>=max returnsmin) vs ordinary116E40(seed,min,max). Reused actual verified116E40 SEED_RollRandomNumber/Limited helper bodies. First earlyreturn199 vs209: native minR9/unitR10/seedR11/maxEBX frame, ours minR10/unitR9 and similarEBX but tailcall116E40 missing10B. Shared result accumulator fixes ordinaryCALL andminR9, but compiler unitRCX/seedR10/maxR11 avoidsRBX entirely169B, stores highseed once beforemodulo rather than nativebranch-specific late. Explicit seedlow/high snapshots inert169. Three compiles, source semanticallyfaithful current169 retained (best.cpp may raw199), no flags/invented operations. Need genuine allocator/helper structure before further spelling.
