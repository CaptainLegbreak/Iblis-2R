
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 00:48:49

# 0x1407DBB70

Drops a reference under the SRW lock at 0x141D5CC08. The last reference unregisters the entry (0x1407E0A30 with &entry+0x38), unlocks, destroys it (0x1407DB7D0), frees its buffer when the capacity at +0x48 is >= 0, and returns the entry to the pool object at 0x141C1C3F0 through vtable slot 4 (tail call). best.cpp has the logic and the vtable call.

Two things are left:
1. Argument 1 of 0x1407E0A30 is never set up in the original (rcx is whatever the lock call left). It needs a `build/ltcg_dropped_args.json` entry: arg 1 of 0x1407E0A30, which the user hasn't approved. best.cpp passes nullptr.
2. The original saves rbx only around the buffer free (`mov [rsp+0x30],rbx` after the capacity test, restored before the pool call), which lets the pool call be a tail jump. Ours saves rbx at the top of the last-reference branch and restores it at the end, so there's no tail call. I tried the buffer free inline and as nested inline helpers; it didn't move.

## 2r-l7c7 (claude-cloud7), 2026-12-21 22:50:09Z

# 0x1407DBB70 (2r-l7c7, 2026-12-21)

The dropped-args entry for arg 1 of 0x1407E0A30 is now in (commit d237524e95), so that part is settled: with the setup stripped we are 155 bytes against 161.

The 6 bytes left are the rbx shrink-wrap and the tail call lane 4 described: the original saves rbx only around the buffer free (after the capacity test) and restores it before the pool call, so the pool free through vtable slot 4 is a `jmp`. Ours saves rbx at the top of the last-reference branch, so the pool call is a `call` followed by the restore.

Tried this time without effect: the free path split into nested inline helpers (FreeBuffer/Delete) with an if/else body, and the buffer at +0x38 as a member struct {pData, nSize, nCapacity} with an inline destructor called explicitly (that also moves the pData load after the allocator call, which is wrong; the original reads pData first). best.cpp is unchanged from lane 4's.
