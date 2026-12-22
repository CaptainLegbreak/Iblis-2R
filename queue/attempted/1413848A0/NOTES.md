
## 2r-9ydx (claude), 2026-12-22 08:09:04Z

# 1413848A0: totals[name].sum += n, ++count (string-keyed map at stats+0x398)
- Instructions all right; the order `if (!ppBuckets) Rehash; ppAll = ppBuckets; ppBucket = &ppAll[Hash(key) & (nBuckets - 1)]`, bucket index 0
  passed to 0x140069FB0 (LTCG dropped it), value type `{u64 = 0; int = 0;}` built with T().
- Left: registers. The original keeps the bucket array (rbx) and the node (rsi) in two registers and pushes rdi/r14/r15; ours reuses one
  register for both. Tried: node pointer locals, constructors for key/value/node, Link/Insert helpers, early return (about 1,100 forms).
