
## 2r-l40k (claude), 2026-12-25 01:26:54Z

# 0x140164DD0: start a pending request (allocates the 0x5D0-byte record, fills it, adds it to the object map)

best.cpp has the original's instructions in its order but for the zero: the original keeps 0 in r15 (`xor r15d,r15d`
first, then `mov [mem], r15d/r15b`, `lea r8d,[r15+0x10]`), ours writes immediates, which also moves the callee-saved
registers (rbx/rbp/rsi/rdi/r14/r15 against ours rbp/rsi/rdi/r14/r15).

What it took: `#pragma function(memset)` (with the intrinsic, the compiler drops the pNull/bFlag stores after the
memset; the original keeps them); the allocator's slot read into a local function pointer (`call r9`); the escaped
copy (`&pMemory` passed to 0x14014ED20) kept apart from the pointer the fields are written through.
