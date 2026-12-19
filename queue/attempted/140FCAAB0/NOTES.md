
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 23:24:16

# 0x140FCAAB0 notes (lane 4)

best.cpp is byte-identical except one register choice: the original computes the row index as
`lea ecx, [rax-1]` then zeroes eax for the loop counter and shifts rcx; ours does `dec eax; shl rax, 4` and zeroes
eax after (same length, 22 bytes differ in place). Tried: row index before/after the matrix copy, int vs unsigned
index and counter, counter declared early (changes the counter to r8d), inline Axis() helper, written-out abs,
memcpy for the 12-byte copy, const buffer, float[4][4] vs Quat rows, pointer source then copy. None moved it.
Uses the verified Matrix_14104E650 / AlignedMatrix_14104E650 for g_142091C90.
