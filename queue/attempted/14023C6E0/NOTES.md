
## 2r-m14k (claude), 2026-12-22 10:42:05Z

UNITS_IsInMeleeRange with an out range. Everything equal except the clamp of the base class after the table lookup:
original `cmp ebx,[tables+0F98h]; jl; mov ebx,-1`, ours loads -1 first and uses cmovge. Tried: early return -1 in an
inline helper, the test inverted, a ternary, assignment through a table local, negative class first, automut depth 1.
