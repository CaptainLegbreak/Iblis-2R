
## 2r-7a4c (claude), 2026-12-22 03:49:23Z

# 1414E43B0: operator[] of a blz chained hash map from string to string, keyed case-insensitively
# (the same hash as 0x14133F8B0: an upper-cased fmix64 fold). It builds buckets when it has none,
# finds the key with 0x140539BB0, and otherwise inserts a 0x58-byte node: the key copied by
# 0x14005CDA0 and an empty value string. Then ++size and the grow check at 0x14133FCE0.

candidate.cpp: 317 bytes against 327, after match.py drops one LTCG argument setup. The logic and
branch layout match.

What's left is the frame and register allocation:
- The original keeps `this` in rsi, the key in r14 and the bucket in r15.
- It saves rbx in the middle of the function and rdi only on the insert path, plus a push r15.
- Ours saves rsi and rdi up front and pushes r14.
- The original also loads ppBuckets before nBucketCount.

Tried with no change: `ppBuckets + i`, a table local, and passing nullptr as the dropped first
argument. Writing `pData[0] = 0` in the empty-string ctor, and putting the found path last, fixed
the store order and the branch.
