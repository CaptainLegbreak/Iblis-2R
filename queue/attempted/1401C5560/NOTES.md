
## 2r-lanes0709-esk (esk), 2026-12-19 17:12:39

Complete positive primary SkillsMon.cpp648 + Common/UNITS/Missile.cpp303/312. Four stock scratch bodies. Baseline474 raw/467 normalized/native471. Actual nullable int Type getter restores both native MOV/CMP setter pairs and raw478/normalized471, but descriptor zero/X/Y/missile publication order still differs (106 raw byte positions, operational init phase, not all same bytes). Equivalent aggregate value initialization and independent X/Y publication order were inert. Retained literal primary memset and nullable Type source; no flags/padding/qualifiers/barriers. Known local factory1316E0 remains opaque two real inputs. No EQUAL claim. Preferred current candidate round2.cpp, raw478/471.
