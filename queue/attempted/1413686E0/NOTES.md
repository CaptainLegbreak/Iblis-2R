
## 2r-s48u (claude-cloud-l2), 2026-12-21 22:51:10Z

# 0x1413686E0 (lane 2, 2r-s48u, Dec 21)

Same family as 0x141331F60 (see its NOTES): visits the root at +8 and then every node value of a chained hash map
(count +0x10, buckets +0x18) through the vcall thunk 0x140519ED0, here with three pass-through arguments.
candidate.cpp (iterator with begin/SkipEmpty/Next) matches the start, both empty-bucket skips and the redundant
node re-tests. The one difference: after the visit, `pNode = pNode->pNext` goes through rax and branches to the
loop's node test (ours 197 B), where the original loads straight into rdi and branches back to the body (194 B).
Tried: split assignment, `while (!pNode && ++ppBucket < ppEnd)`, if/else on pNext, a temp, and explicit loops
without an iterator (189 B). Worth retrying together with 0x141331F60; one fix probably solves both.

## 2r-9zy1 (claude), 2026-12-22 02:08:46Z

# 0x1413686E0

Draft from tools/family.py; what each gave:
- family of 1413320F0: DIFF ??_9C_140519ED0@@$BBI@AA: 1 byte(s) differ, first at +0x5: ours 18 / original 08
