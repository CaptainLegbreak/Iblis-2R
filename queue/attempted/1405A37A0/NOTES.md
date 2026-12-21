
## 2r-c104 (claude), 2026-12-21 22:07:07Z

# 0x1405A37A0 (move a blz vector of 0x138-byte elements; move-into-array family, see 0x140539C80)

Best: candidate.cpp, 76 of 76 instructions, 300 vs 301 bytes. Unlike its siblings the original does not build the zero
at entry (`cmp [rdx+0x10], 0; jl`), so only allocation differs: original this = r14, mask then output pointer = rsi,
count = rbp, last = rdi; ours this = rsi, mask = rdi, count = r14, last = rbp.
The source's capacity word is cleared last (after pData and nSize). No effect: member functions, a separate
uninitialized-move helper, bitfield or word capacity store, negated condition, nSize = 0 before or after the count.
Worse: recomputing the size from pOut (328 bytes).
