
## 2r-lanes0406-esk (esk), 2026-12-17 13:05:53

Original-image compatibility: mandatory guarded runner original88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c;105 missing/recovered pages excluded. Fixed settings, offline ordinary gameplay only. No game/direct compiler/shared tools changes.

Six fresh compiles. Baseline584B/51 actualdifferences; ternaryselector585 worse, Select accessor inert51. Inverting selector to <= preserves tie behavior and fixes native CMOVA polarity/register roles,41diff. Incoming data snapshot before clearing borrowed flag fixes8more,33diff. End/Terminate and addition swap inert33. Remaining first+FC native loads data before size addition, source loads size then data; epilogue restore/store scheduling also differs. All584 bytes same length; three memcpy branches and allocator/free maintain owned/borrowed semantics. No qualifiers/barriers/extra fields. Complete clean33source retained. Private variants in lanes0406-resume-batch2.
