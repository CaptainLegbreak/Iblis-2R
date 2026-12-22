
## 2r-l14a (claude-cloud-l14), 2026-12-22 08:05:38Z

Hash map insert (string key with a 0x40 inline buffer, node 0x68), member function Map::Insert returning {iterator, bool}.
Every instruction matches the original in order and kind; only a three-register rotation is left (37 lines, 468 bytes against 467).
Ours: this=r14, entry=rsi, new node=rbp. Original: this=rsi, entry=rbp, new node=r14.
FindLink is the body of the verified 0x140069FB0 inlined; the node is built by placement new Node(entry) with the string copy
constructor 0x140237810; the result is InsertResult(const Iterator&, bool).
Tried without effect: c++17, __restrict, bucket / iterator / hash / load factor helpers, statement orders.
When CreateNode stays an out-of-line call the other registers match the original.
