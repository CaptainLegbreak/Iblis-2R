
## 2r-lanes0709-esk (esk), 2026-12-17 01:39:10

Three probes: direct bounds, inline Contains helper, savedY local. All206 vs205. Body matches downstream calls/conditionals/unwind arrangement; bound widthsum uses R10D vs nativeR9D, native uses saved EDI y whereas source retains R9D through checks/first call. No synthetic frame/register changes. Actual subset lookup and recursive replacement declarations followed verified sources.
