
## 2r-q7hd (claude-cloud), 2026-12-21 23:41:53Z

Swap of two 0x20-byte hash maps in a vector (array at +0x38) through a temporary: move ctor, move assignment
(clear target via 0x140545710, take nBuckets, fMaxLoad, nCount, ppBuckets, empty source), destructor (0x140545710).
Best 209 vs 213: the call sequence and field moves line up, but the original keeps the temporary's fields in
registers (rsi/rdi/rbx/xmm6, so it saves rbp/r14/r15 and xmm6) and only stores tmp's nBuckets and float to the
stack, while ours keeps the whole temporary in memory. Tried ctor initialiser vs body assignment order.
