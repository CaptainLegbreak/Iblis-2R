
## 2r-8hy5 (claude), 2026-12-14 11:12:30

# 0x1409F3200
Logic and loop body match (whitespace bit test 0x100003601, '%' comment skip that re-reads the byte via a char load).
Remaining difference: the original copies pOut to r11 and the reader to r10 and keeps the byte in r8;
ours keeps the byte in r10 and the reader in r11, so the argument setup order around the call differs.
Callee returns int in the image (mov eax, ebp); bool here is a guess.
Family: register allocation.
