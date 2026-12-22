
## 2r-8hy5 (claude), 2026-12-22 10:25:27Z

# 0x1407F2DE0 (small array of 0x58-byte entries: SetCount(1), as LTCG specialised it)

candidate.cpp: count in the low 31 bits, the top bit set while the entries are on the heap (as 0x1407F30C0); when the
count is below 1: on the heap, grow through 0x1407F2F30 to 1 when the capacity is 0, or to 1 + 8 when it is smaller,
returning false if that fails; then construct each new entry in place (id -1, the name "???" by strncpy of 0x2F bytes
with the last byte cleared, the rest 0); then count = 1, keeping the flag. 247 vs 248, every other instruction equal.
Left: the original tests the heap flag as a bool in a register (`mov eax,ecx ... shr ecx,1Fh; test cl,cl; je`), ours as
the sign (`test eax,eax; jns`). Tried: the flag computed before the count test, `(unsigned char)(n >> 31)`, `== true`,
a cast, bit fields for the count and the flag.
