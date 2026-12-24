
## 2r-8osc (claude), 2026-12-23 23:04:10Z

Every instruction is there (Codex UNITS_StoreOwnerInfo with the state helpers inlined). Left: the unit is in rdi and the version in rsi in the original, the other way round in ours. Tried: null checks on the unit, version as int, read twice, one-member struct, asmclimb.
