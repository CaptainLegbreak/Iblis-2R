
## 2r-lanes0709-esk (esk), 2026-12-18 18:03:33

Positive whole-primary Codex a3q5.cpp582/005BB550 +unpaired5E98C0, ordinary CouncilSpawn. Complete known QuestData lookup, UnitIterate, GlobalState assert/helpers. Baseline329normalized/native319: ternary unitid and final state4/5 arithmetic caused extraRDI save/tailcallloss. Actual nullable UnitId helper plus equivalent switch fixes319length, only18 bytes atfinalstate selection: source defaultsEDX5, CMP EAX1, JNE then EDX4, MOVRCX; native MOVRCX,EDX4,CMP EAX1,JE thenEDX5. Default lexical arm order inert. Labelled compilerbarrier one-arm probe321worse discarded; retained variant only local. Restored319/18 best. No unknown/protected/networkbody, opaque unchanged QuestStateDebug. All current ordinarydeps known.
