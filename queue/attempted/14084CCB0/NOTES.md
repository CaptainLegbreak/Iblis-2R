
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 00:48:49

# 0x14084CCB0

Drops a reference under the SRW lock at 0x141E4BEB8. The last reference unregisters the entry (0x140851BE0 with &entry+0x38), unlocks, destroys it (0x14084C910), frees its buffer when the capacity at +0x48 is >= 0, and returns the entry to the pool object at 0x141D0B5C0 through vtable slot 4 (tail call). best.cpp has the logic and the vtable call.

Two things are left:
1. Argument 1 of 0x140851BE0 is never set up in the original (rcx is whatever the lock call left). It needs a `build/ltcg_dropped_args.json` entry: arg 1 of 0x140851BE0, which the user hasn't approved. best.cpp passes nullptr.
2. The original saves rbx only around the buffer free (`mov [rsp+0x30],rbx` after the capacity test, restored before the pool call), which lets the pool call be a tail jump. Ours saves rbx at the top of the last-reference branch and restores it at the end, so there's no tail call. I tried the buffer free inline and as nested inline helpers; it didn't move.
