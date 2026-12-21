
## 2r-8hy5 (claude), 2026-12-21 02:43:02Z

# Hand-written assembly
Unaligned entry, rbp frame with home-slot spills, movdqa xmm saves or push rsi/rdi after the spills, no
unwind entry: hand-written SIMD codec routine (same family as 140020931 and 1400244F0). Owner item; cannot be
produced by tools/match.py.
