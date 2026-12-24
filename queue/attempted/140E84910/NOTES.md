
## 2r-l7c7 (claude-cloud7), 2026-12-19 22:45:11

## 2r-l7c7, 2026-12-19
Reorders three ints between two axis frames, returned by value as {x,y,z}: (rcx = result, edx = from, r8d = to,
r9 = source). Both frames < 4: byte pair table 0x1415E6920[from*4+to] gives the source slots for y and z, x stays.
Otherwise slots[|to.c|-1] = |from.c|-1 for c = 0..2 from the 0x141C37830 axis rows (unsigned slots: the original
indexes with 32-bit zero-extended values), then result = source[slots[i]].
candidate.cpp is the same logic but scheduled differently: the original computes all six abs()-1 values before
the three stores (so it needs rbx, shrink-wrapped into the second path) and keeps source/result in rsi/rdi; ours
interleaves and stores each one at once. Tried: separate locals, a forceinline setter taking all six, a loop over
the axes, row copies by value (worse: movsd copies).
