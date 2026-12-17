
## 2r-lanes0709-esk (esk), 2026-12-17 02:52:32

Three compiler probes including missing CopyRange declaration then correction. Baseline300B20diff, natural placement-copy helper returning output end (unused) same body. Matches prior6-byte specialization residual: selfRDI/endRSI versus native selfRSI/endRDI. Explicit tagged capacity view makes new heap storage owned, preserves reused borrowed capacity logic. No synthetic saves/padding.
