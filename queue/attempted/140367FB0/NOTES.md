
## 2r-lanes0709-esk (esk), 2026-12-16 23:05:01

Player-only skill metadata query: invalid/nonplayer returns1; valid player version1..3; id>=0 and signed count11F0; verified06CD90 record; mode chooses flags at27bit6 or28bit7. Baseline174raw/167norm vs162: compiler emits SHR/AND for firstboolean and signed CMPbyte for second instead native TEST/branch and TEST/CMOVNE. Recovered underlying DWORD flag view24bit30 and28bit7 is semantically equivalent for proved bits but same167. Earlyreturn modefirst shares return1 path and shortens153norm, still wrong second conversion/frameordering. Three grounded probes. No synthetic uses to force scalar flag extraction.
