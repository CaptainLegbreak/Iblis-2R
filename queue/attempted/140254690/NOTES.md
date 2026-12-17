
## 2r-lanes0709-esk (esk), 2026-12-17 06:39:35

Three probes. Actual D2MOO STATLIST_GetUnitStatBonus supplies subtraction algorithm; here full/base calls both do their own itemstat record lookup. Initial235raw/228normalized(native222), C++17 identical. Positive stats scope with shared result0 reduces206normalized but alters register roles and success layout. Native keeps statId<<16 inEDI and layerR15, recomputes LEA key for each call; ours CSE holds packed key inEBP, swaps several saved roles. SourceFull/Base real accessors identified by nativecallsF10/EA0; primary code returns full-base, nullable stats0 and D2_ASSERT unit. Do not substitute opaque clobber helpers. Reconstructed prefix version1BD/statlist88.
