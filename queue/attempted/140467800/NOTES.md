
## 2r-lanes0709-esk (esk), 2026-12-18 19:58:46

Three meaningful probes. Initial 544 left actual local PetCount calls. Force-inline complete real PetCount restores 604 raw/590 normalized vs native 584. Complete verified private GetSkill body produced same caller and helper 108 raw vs native 101 (assert-message setup gap); no helper parity/clobber claim. Restored force-petcount604.cpp. Remaining includes extra MOV R9D,R15D before full seven-formal GetSummon and XOR R8D,R8D before full four-formal UpdateSummonAI, plus level/id R12/R15 roles and constructor argument scheduling. These are setup differences, NOT proven unused parameters. All source formals/asserts retained; no exact claim.
