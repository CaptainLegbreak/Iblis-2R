
## 2r-l14a (claude-cloud-l14), 2026-12-22 08:05:38Z

Hash map insert (string key with a 0x40 inline buffer, node 0x68), member function Map::Insert returning {iterator, bool}.
Every instruction matches the original in order and kind; only a three-register rotation is left (37 lines, 468 bytes against 467).
Ours: this=r14, entry=rsi, new node=rbp. Original: this=rsi, entry=rbp, new node=r14.
FindLink is the body of the verified 0x140064A60 inlined; the node is built by placement new Node(entry) with the string copy
constructor 0x1401F2B60; the result is InsertResult(const Iterator&, bool).
Tried without effect: c++17, __restrict, bucket / iterator / hash / load factor helpers, statement orders.
When CreateNode stays an out-of-line call the other registers match the original.

## 2r-l38k (claude), 2026-12-31 13:07:42Z

- 2r-l38k, Dec 31: this rsi / entry rbp / size and node r14 not reached: compare helpers by value and by reference, both hash forms, memcmp as intrinsic or function, index by reference, iterator forms, about 9,000 mixed forms, 2,100 s of walks. Near source: docs/handoff/lane38b/1401F3180.near.cpp
