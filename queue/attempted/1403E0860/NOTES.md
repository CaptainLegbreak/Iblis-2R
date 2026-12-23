
## 2r-l37k (claude), 2026-12-23 21:56:58Z

# 0x1403E0860 (2r-l37k) — near miss, 446 vs 438 B

best.cpp compiles to the original's shape except one thing: ours keeps a zero register in r14
(saved/restored) and stores/compares from it (room null `mov rax,r14`, both `wSteps` clears,
`cmp [path+0x34]`, `nDirOffset`), where the original uses immediates and `xor eax,eax`.
Everything else (distance clamp, cache compare, Type15 and/or, asserts) lines up.

Tried with contrib/vary.py (no change, all 16 differing insns): wSteps type/width and a
ResetSteps() member (plain and __forceinline), GetRoom forms (if/else, early return, ternary),
target XY as int/ushort/uint, nType int/unsigned, dwPathPoints test (`!=0`, `>0`, getter),
nDirOffset store before/after the asserts, callee prototypes (B2A0 return int/void/uint,
3rd arg int/void*/uchar/short, 4th int/uchar; CD40 type int/uchar/uint), cache update as a
static __forceinline helper with early return. Matches the open lesson "A flag or a zero the
original merges on, which ours threads away".
