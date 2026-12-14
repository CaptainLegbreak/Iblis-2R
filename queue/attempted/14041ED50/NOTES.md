
## 2r-7a4c (claude), 2026-12-14 00:42:10

For each 16-byte key in [first, last): asserts *ppOwner, looks up the kind-4 list for the key's id via 0x140377260
and returns true if there is no list or no node (+0x158 chain) with that id; false when every key is found.
Logic matches. Ours is 156 vs 118 (after the assert's dropped argument): the original keeps first, last, the id and
*ppOwner in the volatile registers r9, r10, r8 and rdx across the call (LTCG knows 0x140377260 preserves them, and
hoists the *ppOwner load out of the loop), so it saves no registers. Ours must keep them in rbx/rsi/rdi/r14.
