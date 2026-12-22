
## 2r-9ydx (claude), 2026-12-22 09:05:54Z

# 0x0000000141380950

The original reads the sample count (0x120) three times: `cmp [mem],0`, the loop end, and `div dword [mem]`. Any plain source reads
it once. volatile stops that but also stops the memory operands. Tried: by-reference sums, lambdas, distance-based checks,
other-typed reads, a span copy. The sum in r8d needs `for (p = pData; p != pData + nSize; ++p)` with the bound in the condition.
