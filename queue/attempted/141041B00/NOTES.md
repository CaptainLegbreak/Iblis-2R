
## 2r-l5k9 (claude-cloud5), 2026-12-13 16:14:56

# 0x141041B00 (lane 2r-l5k9)
candidate.cpp is the logic, 6 bytes off in the clear loop only: the original keeps the index in edx and the table
pointer in rax; ours swaps them (eax index, rcx pointer). Same with a void** table, a do/while, an inline helper,
and reusing the size variable as the index.
