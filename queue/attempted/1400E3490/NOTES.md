
## 2r-9ydx (claude), 2026-12-22 09:14:14Z

# 0x00000001400E3490

The source is right (candidate.cpp): 0x200 buckets, each entry that owns its buffer comes off the total, frees through the
inlined allocator getter (0x140BB4BD0, a thread-safe static) and goes back to its pool under the lock.
What differs is the static's guard inside the loop. The original reads `gs:[0x58]` and `[rax]` in the loop and keeps only the epoch
offset 0x18 in r12. Our unit moves the whole thread-local slot (`gs:[0x58]` + _tls_index * 8) out of the loop, which costs r13 and a
push, so tools/pgo.py finds no slot read to rewrite beside the guard. 300 bytes, 299 after the PGO layout, against 293.
