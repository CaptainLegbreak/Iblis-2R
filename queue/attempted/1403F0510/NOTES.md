
## 2r-lanes0709-esk (esk), 2026-12-17 13:00:10

Baseline202/native175. Quest loop, missing/disabled fallback and offsets match. Observed callee3DB9C0 static gameplay code reads only slots1-5 and9; slots6-8 untouched. Explicitly labelled empty-slot physical model still emits three byte-zero stack stores and saves RDI for shared constant1, so does not recover original omitted setups. Word state predicate compiles TEST-word instead of native separate byte compares. Needs real source/unused-slot treatment, no invented full callee body. No broader reference acquisition.
