
## 2r-lanes0709-esk (esk), 2026-12-17 02:09:45

Five compiles. Baseline287B used two saved XMM registers and wrong NaN rejection. Ordered-positive t/u range checks corrected NaN behavior (291). Actual Point delta value plus in-place *=t and split numerator products yielded259B34diff using only native saved XMM6. Separate result Point259B73diff discarded; const firstthree Point values and swapped numerator sum remained259B34diff. Remaining permuted stack homes end08/dir10/origin18 vs native end18/dir08/origin10, plus numerator load/product order. Current faithful ordered checks retained. No claim of known Codex counterpart.
