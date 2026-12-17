
## 2r-lanes0406-esk (esk), 2026-12-17 12:09:11

Original-image compatibility: mandatory original-image runner; dump SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c,105 missing/recovered pages excluded. Fixed compiler/settings unchanged. No game execution/direct compiler/shared verifier changes.

Three fresh compiles. Baseline360 length but relocation check fails at+5f because actual call offset differs; this is NOT same-length code equality or real wrong callee declaration. Max=5 then if(evaluated>max)max=evaluated fixes actual ECX CMOVG/IDIV source phase, gives344/native360. Native loads flag byte then separate TEST40/20, source combines memory TEST60 even with unsigned/bool inline Flag; native idRBX/nextRDI vs sourceidRDI/nextRBX. Event kind8 removal, saved next pointer, interval frame rounding and all-mode id=-1/extra remap retained. No forged callee target; canonical signatures maintained. Need actual flag predicate/source boundary and consequent saved-role allocation.
Wind-down: root instructed finish current batch, no new claims, preserve/checkpoint then PARK.
