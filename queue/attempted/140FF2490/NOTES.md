
## 2r-l5k9 (claude-cloud5), 2026-12-13 16:16:30

# 0x140FF2490 (lane 2r-l5k9)
Two table lookups by (mode capped at 1 / at 2, kind at +0x60, bit 7 of +0x34); tables are flat void* arrays at
0x1416D1A30 (2x4x2) and 0x1416D1970 (3x4x2), indexed in 32-bit math. candidate.cpp gets the branch shape and the
index math, still ~10 bytes off: our cap at 2 becomes cmova (original: cmp 2; jbe; lea r8d,[rax+1]), and our
__ImageBase lea sits before the index math (original computes both indices, then lea rcx,[ImageBase]).
Tried: ternary min (cmova both), three-dim arrays (64-bit index math).
