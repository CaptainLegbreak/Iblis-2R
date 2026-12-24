
## 2r-lanes0709-esk (esk), 2026-12-17 09:17:17

Three scratch compiles. Baseline206B/45 differences. Missing-entry-first branch plus current/end declaration order yields206B/28 differences: native end R15/stat-array R14, source end R14/stat-array R15, saved homes swapped. Packet argument setup also differs ordering at91..A0. Eager cached stats pointer before loop worsens88 bytes and was discarded. Real signatures from254220/33BC50 followed; no fabricated callee clobbers.
