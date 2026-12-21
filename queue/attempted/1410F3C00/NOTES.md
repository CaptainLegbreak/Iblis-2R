
## 2r-8hy5 (claude), 2026-12-21 05:33:00Z

# 1410F3C00 — hash map clear: destroy each node's message, free nodes and bucket array

Map {nBuckets, ppBuckets}; node {pNext, message (vptr g_1417CC7D0, metadata freed by
140A7CCF0, vptr reset to g_14176C5F0)}. Logic matches; left is register allocation for
the cached bucket pointer: the original keeps it in rdi with a rax copy and reloads it
after each non-empty chain; ours picks r14 (and r12/r15 for the vtables) or reloads
every iteration. Tried a direct read, a local refreshed in the chain, and a do-while
with one reload.
