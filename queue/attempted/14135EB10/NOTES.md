
## 2r-8hy5 (claude), 2026-12-21 05:01:34Z

# Hash-map visitor family (siblings of 14130BB60, 141382A20, 1413320F0)

Forwards its arguments through a vcall thunk (140519EA4/EAC/EB4/EBC/ED8/EE8 or a direct
callee) to the first member at +8 and then to every value in the bucket map (count +0x10,
array +0x18, nodes {pNext, pValue}). Generator: /home/claude/scripts/iter/gen.py in chat
2r-8hy5 (variants a-i). Best: the tree's bucket iterator with `it.pNode = *ppBuckets`
read first (registers then match), 197 vs 194 for the three-argument form.

Left in every variant: two jump-threading choices. The original's first empty-bucket scan
exits into the `test rdi` re-check instead of straight out, and after the call the
original does `mov rdi,[rdi]; test rdi; jne body` while ours goes through rax and jumps
to the bottom `test rdi`. Plain loops, do-while, split NextBucket and for(;;) forms all
miss. Probably PGO block layout; an owner call whether this family is reachable.

## 2r-9zy1 (claude), 2026-12-22 02:05:11Z

# 0x14135EB10

Draft from tools/family.py; what each gave:
- family of 1413320F0: DIFF ??_9C_140519EA4@@$BBI@AA: 1 byte(s) differ, first at +0x5: ours 18 / original 10

## 2r-9zy1 (claude), 2026-12-22 04:01:18Z

# 0x14135EB10

Draft from tools/family.py; what each gave:
- family of 1413320F0: DIFF ??_9C_140519EA4@@$BBI@AA: 1 byte(s) differ, first at +0x5: ours 18 / original 10
