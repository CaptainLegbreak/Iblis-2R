
## 2r-lanes0709-esk (esk), 2026-12-17 03:16:02

Recovered RNG seed64 multiply6AC690C5, repeated index1F0 storesa100/b13C, cached room width/height64/160 switch and table record24/28 x/y. Corrected initial padding8 to align arrays/index; first two compilations208B (first offsetwrong, secondcorrect). CachedRoom reference176B; real inlineRoom::Set helper same176B. Native forms RCX = base+index*16 then stores+10/+14 and preserves version inR8; ours uses RAX doubled index/scaled stores and retains versionECX, accounts8B size gap. Native full branch body and seedstore shape preserved; no invented operations. Source offset/header model inferred from observed accesses, not complete original type.
