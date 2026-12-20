
## 2r-l7c7 (claude-cloud7), 2026-12-20 00:19:46

# 0x1409D5AC0 notes (lane 7, 2r-l7c7)

Frees five working buffers through a C-style allocator (function pointer at +0x10, called with the allocator
itself), clears counts, then copies the 0x48-byte state at +0x18 to +0x60 (saved restart point).

Best source (candidate.cpp): everything matches up to the tail. Ours lets the scheduler sink the stores to +0x08 and
+0x10 into the state copy and interleave the copy's loads; the original keeps every store first and copies strictly
load/store, load/store (as if the copy could alias). Tried: five orders of the reset statements, memcpy, clearing
the outer fields after the copy. The fix is probably a source shape that makes the copy opaque to scheduling.
