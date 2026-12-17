
## 2r-lanes0709-esk (esk), 2026-12-17 09:57:51

Three scratch compiles295→282→282/native271. Actual guarded7CD3B0 proves full64R8 count (MOVR10,R8 and64-bit bound arithmetic); declarationcorrected/labelled againstolderint-onlyregistry. Genericunsigned Clamp reproduces explicitnonzero/cmov style from verified279CA0, but calling it forlastbool retains extra constant1NV andoverclamps; direct finalbitwrite removes13B to282. ForceinlineClamp/Write inert. Remaining initialQuantityzero paths split/specialize firstWrite, carry extraNV anddifferentbitcount/mask roles versusnativecommoncall. No unproven narrowing or fabricated helpercontract; Quantity getter actualstat14 full source.
