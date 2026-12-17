
## 2r-lanes0709-esk (esk), 2026-12-16 22:44:32

Baseline faithful availability helper + nullsafe type0 client helper gives163 vs211. Compiler fully merges the two tests of unit type (availability then client), eliminating native type1/flags2 checks and redundant type0 path. Native requires late inline boundary: availability null/flags124bit16; type0 modes0/17; type1 unavailable; other flags128bit26; client onlytype0 via player10/clientF0. Distance call2CAF80, thresholds45/4/15 and lastTick50C vs game170. Full semantics maintained; compiler early simplification is blocker. No dead duplicate guards introduced. One baseline enough to identify48B mechanism; classic SUNIT_IsDead005541B0 differsD2R and was reviewed, not blindly adopted.
