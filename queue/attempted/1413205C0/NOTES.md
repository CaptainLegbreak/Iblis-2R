
## 2r-l10k (claude), 2026-12-14 00:12:30

# 0x1413205C0 running stats (avg/min/max/count over a byte sample)

best.cpp is 6 bytes off: only the order of the first two instructions after `movzx eax,[rcx]`.
Original loads `movsd xmm1,[rdx]` (fAverage) before `xorps xmm3,xmm3`; ours zeroes xmm3 first.

What fixed other parts:
- Count: `if (nMode == 1) fCount += v; else fCount += 1.0;` (a ternary adds in the wrong operand order and loads late).
- Average store before the fMinimum load: `fAverage += v; fAverage *= 0.5;` in the else (one expression stores late).

Tried for the xorps order without change: `0.0 == x`, `!x`, `!=` with swapped branches, `/ 2`, a local for
fAverage (worse), references instead of pointers, C++17, non-const sample pointer, int/uchar sample locals (reload,
longer). Not tried: the function being a member of the stats struct (this in rdx is impossible, so likely free),
a caller-specific LTCG specialisation, double stored in another layout.
