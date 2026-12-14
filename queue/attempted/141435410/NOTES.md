
## 2r-8hy5 (claude), 2026-12-14 16:45:42

# 0x141435410
ASCII case-insensitive string equality (same pointer true, a null false, loop while *a and lower(*a)==lower(*b), return *a==*b).
Logic matches; the gap is register allocation (original keeps the right pointer in r11 and the left-minus-right offset in rcx,
and lowercases the left char first). Tried: compare order both ways, for/while forms, index form, char/unsigned char/int ToLower.
Closest: candidate.cpp (135 vs 137 bytes).
