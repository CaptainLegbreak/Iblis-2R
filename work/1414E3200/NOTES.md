# 0x1414E3200 (hash map operator[], node 0x98, value at +0x88)

`candidate.cpp` is five lines off (330 bytes against 328), after about 3500 variants by 2r-9ydx:

- The call to 0x1414E3740 never sets its first argument (rcx). The callee doesn't read rcx, so link-time code
  generation dropped it. Ours has one `xor ecx, ecx`. It isn't in `build/ltcg_dropped_args.json`; the owner's call.
- The new node's `pNext`: the original reads `*ppBucket` after the allocation (`mov rcx, [r14]`) yet still saves and
  restores rbx around the block without using it. Ours either reads it early into rbx, or reads it late and saves no rbx.
  Something that lived in rbx was removed late (a dropped argument would do that too).

What fits: allocator through a vtable struct with `pfAlloc` in a local, node made in an inline helper, counts turned
into float inline, `pNode = Insert(...)` or the same written in place.
