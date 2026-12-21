
## 2r-cl07 (claude), 2026-12-21 05:45:04Z

# 0x140F82510 notes (2r-cl07)

Pool acquire routine of the same family as queue/attempted/140EDF040 (see its NOTES.md): walks the pool chain
taking a free index under each pool's lock, adds a new pool (hooked allocator, align 0x80) after the first when
none has room, and returns a ref (lock inc at +8). Here: 256 entries of 0xA0 bytes, pool constructor 0x140F460D0.

candidate.cpp computes the entry on each path and shares the ref tail (`goto found`), which gets the original's two
address computations. Left: registers. The original keeps the pool in rsi (reusing it for the new pool), the
index in edi, the hidden return in r14 and the first pool in r15, and saves rbx without ever using it. Ours puts the
pool in rbx and the index in ebp, so the index*stride lea is longer. Tried: separate returns (larger).
