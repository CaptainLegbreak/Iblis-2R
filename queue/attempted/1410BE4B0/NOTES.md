
## 2r-8hy5 (claude), 2026-12-21 05:26:13Z

# 1410BE4B0 — stream buffer setbuf

Sync() (slot 4) == -1 returns 0; frees an owned buffer through the lazy default allocator;
size 0 uses the one-character inline buffer at +0x58 (not owned, size forced to 0), else the
given buffer, owned when it is null; then size and the six get/put pointers cleared.
Best (191 vs 196, registers right): writing `nSize = 0` in the size-0 branch. Left: the
original keeps the buffer/own stores inside each branch (own then buffer in the size-0 path,
buffer then sete/own in the other); MSVC here sinks both into one tail store. Tried four
branch shapes.
