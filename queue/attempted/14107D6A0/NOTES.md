
## 2r-c104 (claude), 2026-12-22 03:11:37Z

A deleter's operator()(Session*) : inlines ~Session (cancel every request left in a hash table, then the members'
destructors) and GetAllocator()->Free. All member types, offsets and calls are right in the best source.

What mattered: `Table& t = tRequests;` before the loop gives the original's this in rdi and its saved-but-unused rbx;
the 24-byte iterator {node, bucket, end} filled through an assignment (`r = Iterator(...)`, return r) gives the two stack
copies (movups); the loop must be `++ppBucket; while (ppBucket < ppEnd) {...; ++ppBucket;}` (not `while (++p < e)`).

Left: registers in the loop only. The original has the interface global in rcx, the bucket cursor and node in rdx, first
node r8, end r9; ours has the global in r9 (copied to rcx for the call) and everything else one register earlier. With a
local (`if (I* p = g) p->Cancel(..)`) the call sequence is the original's, but the load is no longer moved to the loop's
ends. Tried: loads first/last/explicitly loop-carried, for/do/while forms, wrapper functions taking the node, id or a
reference to it, six Skip() forms, iterator constructor forms, C++17.
