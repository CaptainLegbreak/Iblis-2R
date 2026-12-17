
## 2r-lanes0709-esk (esk), 2026-12-17 08:01:53

Three scratch probes. Initial bool changed source241 normalized/native241 with11 different epilogue bytes only: source restores RBX before MOVZX EAX,BPL, native restores R14 then MOVZX then RBP/RBX. All loop/assert/table/calls exact, no callee unknown blocker. unsigned-char accumulator inert; explicit changed?1:0 grows245 normalized (discarded). Restored best source. Do not interpret first difference as body/semantic mismatch; epilogue save restore ordering is the only verified initial residue.
