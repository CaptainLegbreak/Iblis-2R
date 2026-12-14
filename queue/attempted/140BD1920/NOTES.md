
## 2r-8hy5 (claude), 2026-12-14 05:24:10

Classifies a double from its two words: 0 zero, -2 subnormal, -1 normal, 1 infinity, 3 signalling NaN (bit 19 clear), 4 the negative quiet NaN with only bit 19 set and low word 0, 2 other quiet NaN (the _dclass values plus two NaN kinds). Logic matches. Differences: the original keeps the low word in eax and the high word in edx, recomputes hi & 0x7FF00000 for the second test (no CSE), and returns the low word (known 0) for the zero case; ours keeps the 64-bit value in rcx, CSEs the exponent mask and returns a literal. Tried a union of two words, an int64 pun with low then high, `return nLow` and `return nMantissa + 1` for the literals. 119 vs 125 bytes. Family: CSE/register choice.
