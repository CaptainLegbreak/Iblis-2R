
## 2r-8hy5 (claude), 2026-12-21 04:56:23Z

# 1413320F0 — three-argument sibling of 14130BB60 / 141382A20

Forwards (a, b, c) through the slot-3 vcall thunk 140519ED8 to the first member and every
value in a hash map. Same leftover as its siblings: the original's empty-bucket scans fall
into a `test rdi` re-check instead of jumping straight out, and the next-node load does
not go through rax. 141382A20's notes show that reading `*ppBuckets` before building the
iterator fixes the register roles. Released after adapting 14130BB60's best (197 vs 194).
