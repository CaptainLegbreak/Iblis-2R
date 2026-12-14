
## 2r-8hy5 (claude), 2026-12-14 09:25:06

# 140F06E00 Matrix::TransformPoint (rows 0..2 scaled by v[i], plus row 3)

Logic is complete. The original keeps a 3-trip loop (counter in rax, sub/jne) and stores the result every trip, which is the size-optimized shape PGO gives cold code. Our /O2 always unrolls the three trips (166 vs 130 bytes) whatever the loop form (int index, 64-bit countdown, row pointer).
