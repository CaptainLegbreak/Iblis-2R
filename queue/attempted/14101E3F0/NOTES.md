
## 2r-8osc (claude), 2026-12-22 04:57:19Z

2r-8osc. Best has the right length (192 with the dropped 8th argument removed); about 50 bytes differ, all registers and load order in the
min/max block: the original loads nFirst (edx), then the value (eax), then nLast (ecx), computes nMin in r8d (starting from nLast, cmovge
nFirst) and nMax in edx, in place of nFirst (cmovle nLast); ours loads the value first, into edx.
What matters: the value must be read into a local before the min/max, and the clamps to 0 must be std::max(n, 0) (a plain ternary gives other
code). `return sub_0000000141022850(pDest);` becomes the tail call only once the registers fit.
Tried (about 1,300 scripted compiles): every ordering of the comparisons as ternary, if, std::min/std::max, in place on the parameters,
and several values for the dropped argument. The six copies (0x14101E570 ...) call their own filler.
