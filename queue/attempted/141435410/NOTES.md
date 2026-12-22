
## 2r-8hy5 (claude), 2026-12-14 16:45:42

# 0x141435410
ASCII case-insensitive string equality (same pointer true, a null false, loop while *a and lower(*a)==lower(*b), return *a==*b).
Logic matches; the gap is register allocation (original keeps the right pointer in r11 and the left-minus-right offset in rcx,
and lowercases the left char first). Tried: compare order both ways, for/while forms, index form, char/unsigned char/int ToLower.
Closest: candidate.cpp (135 vs 137 bytes).

## 2r-5d28 (claude), 2026-12-22 19:34:01Z

# 141435410 (2r-5d28)
Case-insensitive compare of a string with a buffer. The candidate is right in everything but one register: the image keeps the left
pointer in rcx (its argument register) and moves only the right one, to r11; this unit moves both (r11 left, r10 right), so it is 2 bytes
short in places and 135 bytes in all against 137. ToLower as `c >= 'A' && c <= 'Z' ? (char)(c + 0x20) : c`.
Tried: about 4,500 variants (ToLower forms, parameter types, loop forms, inline layers, heads), contrib/reshape.py, contrib/asmclimb.py.
