
## 2r-djd1 (claude-cloud-l3), 2026-12-13 12:10:11

# 0x141320FD0 (lane 2r-djd1)
Running statistics (halving average with constant 0.5, minimum where an unset 0 takes the sample, maximum, total
that adds the sample in mode 1 or 1.0 otherwise). candidate.cpp is 105/105; only two instructions swap: the original
stores the average (`movsd [rdx],xmm1`) before loading the minimum (`movsd xmm2,[rdx+8]`); ours loads first.
Tried ternary vs if/else, an average local, and `<` vs `>` for the minimum test.
