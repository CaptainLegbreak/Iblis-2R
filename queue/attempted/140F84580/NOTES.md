
## 2r-8hy5 (claude), 2026-12-21 01:12:12

# 140F84580 notes (2r-8hy5)
Range ctor over three optional sources (min @src+8, max @src+0xC): store the 3 pointers, zero min/max (one qword),
then if any source is set: min = +inf (1407E3050), max = -inf (140EDB560), store; per set source fold with
_mm_min_ss/_mm_max_ss(_mm_set_ss, _mm_set_ss) and store both. The two callees must be in the unit as
noinline bodies in an anonymous namespace (IPRA: rcx/rdx/r8/r9 live across the calls).
Best 218 vs 220: the body is instruction-for-instruction the same apart from block layout: the original puts the
all-null exit at the end and shares one epilogue (`mov rax,rcx` at the join), ours returns early at the top, and
two store pairs swap order. Tried `||`, `!= nullptr`, `!(!a && !b && !c)` and an early return. PGO layout.
