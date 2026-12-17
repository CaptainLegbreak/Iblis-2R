
## 2r-lanes0709-esk (esk), 2026-12-17 10:53:29

3 scratch probes, all165 vs181 B. Flattened 8x5 table and unsigned32 row index inert. Source strength-reduces index into advancing table pointer/countdown loop; original retains signed64 i and row*5 separate, derives address each iteration and saves R14. Need genuine table accessor/index boundary, not padding. First source actual64-bit seed recurrence and five stat calls correct.
