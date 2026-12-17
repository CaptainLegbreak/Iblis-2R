
## 2r-lanes0406-esk (esk), 2026-12-17 09:36:25

8 scratches. Retained clean freshly reproduced346B/native349, not3 actual byte differences. Event generation/dispatch/cleanup, branch semantics, register roles, saves and callback state all fit; native computes full byte offset24*key with SHL RCX,3 before UI test and uses unscaled [RCX+RBP] accesses, while compiler folds*8 into table memory operands. Actual unsigned key and Message::Finish currentUI return fixes initial338B source and UI conditional reloads; up sibling155510 independently EQUAL331. Ordinary Activate helper and explicit byte-offset arithmetic inert; selected volatile record qualification357 worse and removed. Last source has no qualifiers/barriers/extra accesses, obsolete Activate helper removed; best.cpp updated tied346 to this minimized freshly compiled source. No exact or sole verifier-gate claim.

Original-image guarded runner checksum88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c, missing/recovered pages excluded.
