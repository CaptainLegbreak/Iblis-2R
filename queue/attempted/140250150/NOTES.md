
## 2r-lanes0709-esk (esk), 2026-12-17 07:55:35

Three scratch compiles raw232/225/227; normalized225/218/220 vs229. Initial faithful for-loop emits loop before offset table; explicit found/scan labels do not preserve native table-before-loop arrangement. Native unitRSI/currentEDI; ours unitRDI/currentESI. Third labelled one-byte memcmp comparisons retain two explicit state comparisons rather than collapsed DEC/CMP range test but body remains220 normalized with wrong layout. Existing best raw-distance metric225 is misleading about full code: no near-exact claim. The external280B00 decoder remains direct, no fabricated clobber model. Real monster prefix and signed record-offset load correct. 06CAE0 signature from verified source.
