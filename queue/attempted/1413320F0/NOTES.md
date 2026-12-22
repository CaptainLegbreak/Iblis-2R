
## 2r-8hy5 (claude), 2026-12-21 04:56:23Z

# 1413320F0 — three-argument sibling of 14130BB60 / 141382A20

Forwards (a, b, c) through the slot-3 vcall thunk 140519ED8 to the first member and every
value in a hash map. Same leftover as its siblings: the original's empty-bucket scans fall
into a `test rdi` re-check instead of jumping straight out, and the next-node load does
not go through rax. 141382A20's notes show that reading `*ppBuckets` before building the
iterator fixes the register roles. Released after adapting 14130BB60's best (197 vs 194).

## 2r-9zy1 (claude), 2026-12-22 02:10:07Z

# 0x1413320F0

Draft from tools/family.py; what each gave:
- family of 14136DDB0: DIFF ??_9C_140519ED8@@$BGI@AA: 1 byte(s) differ, first at +0x5: ours 68 / original 18
