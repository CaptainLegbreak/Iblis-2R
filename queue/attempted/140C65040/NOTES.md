
## 2r-8hy5 (claude), 2026-12-22 05:48:56Z

# 0x140C65040 (262 bytes): erase the first tree entry matching a request

Candidate in this folder is one ordering difference from EQUAL.

What matches:
- Tree at this+0x88 is RBTree_140C69C30 (end sentinel is the tree itself); erase is sub_140C69C30.
- 0x140C60CA0 / 0x140C60C80 copied in as `static __declspec(noinline)` with their markers, so the request,
  node and end stay in r11/rdx/r10 across the calls (MATCHING_LESSONS "value kept in r8-r11 across a call").
- Successor inlined as a by-reference increment with `pX = pNode` taken before the right-child test
  (gives `mov rax,[rdx+0x10]; mov rcx,rdx`).
- Want-pair accessor (message) before have-pair (entry) accessor.

Remaining diff at +0x1E..+0x37: the original loads g_141E0F9B8 into r9 before the two calls; ours loads it
right after them. Tried: the global read in the accessor, a local before/after the begin read and guard,
between the two calls, through a const reference, calls before the guard (then they are not sunk and
rdi gets pushed), calls inside the loop (global then hoists before them, but the calls are re-run each
pass), and find-then-erase. None put the load before the calls with the calls hoisted.
