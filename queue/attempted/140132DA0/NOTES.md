
## 2r-l7c7 (claude-cloud7), 2026-12-20 02:50:24

# 0x140132DA0: free a singly linked list and its head through the process allocator

Source is complete and believed exact: LTCG inlined the allocator getter (0x140BB4BD0's verified body, a
thread-safe static over g_142093230) into the node loop and kept the call for the head. The candidate defines
that body as a forceinline copy for the loop and calls 0x140BB4BD0 for the head.

Remaining difference is only the PGO thread-safe-static shape: retail folds _tls_index to 0
(mov r14d,0x18; add r14,[gs:58h]) and puts the guard's initialiser inline on the fall-through inside the loop;
ours reads _tls_index and puts the initialiser at the end. match.py's PGO rewrite (tools/pgo.py) did not apply,
likely because the guard sits inside a loop rather than ending the function. Needs a pgo.py extension, not a
source change.
