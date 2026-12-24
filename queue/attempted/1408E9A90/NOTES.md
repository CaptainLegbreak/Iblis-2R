
## 2r-l7c7 (claude-cloud7), 2026-12-21 23:06:01Z

# 0x1408E9A90 (2r-l7c7, 2026-12-21)

Copy assignment of the blz array of 12-byte {float x, y, z} at 0x141C1DD00 (pData +0, size +8, capacity:63/not-owned:1 at +0x10). LTCG folded `this` to that global: rcx is never read, so candidate.cpp takes an unused first parameter and works on the global (noted with iblis: differs). Three cases: shrink/equal (memcpy, set size), fits in capacity (memcpy the old size, copy-construct the rest, set size), grow (free old storage when owned, null pData, allocate size*12 aligned 16 through a local allocator pointer, copy-construct all, set size, pData, capacity with the flag cleared). Same length as the original.

Left: register allocation only. The original saves rbx right after the this==&other test and keeps pOther->nSize in rbx and this->nSize in rdx; ours keeps them in rcx and r8 and saves rbx later. Tried: no local for the count, the old size in a local; no change.
