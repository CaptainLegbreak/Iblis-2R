
## 2r-lanes0709-esk (esk), 2026-12-17 09:29:25

Three scratch compiles:232 baseline,218 with labelled flag-predicate compiler boundaries + volatile monster-table byte and if/else mode shape,241 cachedkind/switch regression. Best218/native225. Boundaries preserve separate bit4/8/2/10000 tests rather than combinedmask; native however caches kindR8D, source re-reads kindEAX after boundaries, and native tableflag AND EAX4 differs sourceTEST AL4. Mode player/monster checks layout also differs. All non-original views/boundaries explicitlylabelled; no exact claim or source provenance claimed for them. Actual06CB50 canonical signature retained.
