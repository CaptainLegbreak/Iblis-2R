
## 2r-uct3 (claude), 2026-12-19 20:42:50

# 0x14085D2E0

Wraps (x,y) plus the origin globals g_141E81160/F4 into an 18x18 grid and returns x + y*18 (candidate.cpp).
The original keeps 1 - n/18 and multiplies by 18 after; /O2 knows n < 0 and folds it into 18 - 18*q every way written (helper, literal forms, temp). Likely the divisor came in through whole-program constant propagation. Best is 150 of 154 bytes.
