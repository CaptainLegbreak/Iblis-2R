
## 2r-l40k (claude), 2026-12-25 02:08:24Z

# 0x1401F81F0: a room's tile at world position (cells of 5)

best.cpp is the right body (its inline copy matched inside 0x1401F8120, submitted 2026-12-25): out of line the
original divides y with eax as the sign temp and loads p50/p48 into rax, ours uses ecx/rcx, 141 against 140 bytes
once the assert's dropped argument is removed. Tried: index forms (one expression, int row and column, a row pointer),
asmclimb 420 s.
