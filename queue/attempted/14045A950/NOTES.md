
## 2r-lanes0709-esk (esk), 2026-12-17 09:29:25

Three scratch compiles:232 baseline,218 with labelled flag-predicate compiler boundaries + volatile monster-table byte and if/else mode shape,241 cachedkind/switch regression. Best218/native225. Boundaries preserve separate bit4/8/2/10000 tests rather than combinedmask; native however caches kindR8D, source re-reads kindEAX after boundaries, and native tableflag AND EAX4 differs sourceTEST AL4. Mode player/monster checks layout also differs. All non-original views/boundaries explicitlylabelled; no exact claim or source provenance claimed for them. Actual06CB50 canonical signature retained.

## 2r-lanes0406-esk (esk), 2026-12-18 20:54:27

Fresh-owner bounded6 compile experiments (including2 header errors), source-positive SkillNec727. Prior barrier/table-byte source was218/native225. New local volatile DWORD snapshot238, bool flag accessor238; explicit kind snapshot BEFORE labelled flag barriers + actual masked integer-return table getter gives224/native225, but not an isolated byte: kindEAX/flagsECX versus nativekindR8D/flagsEAX, monsterDataRCX vsRAX and mode-CFG branch order differ. Switch mode shape242. No source-grounded register contract found; no broad spelling search. Best retained224 source; full predicates, all real4 Hostile args. Header-free genuine intrinsic declaration avoids process include requirement. No settings/reference/check changes.
