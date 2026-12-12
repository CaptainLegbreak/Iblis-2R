
## 2r-hhbb (claude), 2026-12-12 22:14:07

Logic is certain: `if (nCapacity(+0x18, signed 64) >= 0) sub_140BB4BD0()->Free(pMemory(+8));` with the free as a tail vcall (slot 4).
The original shrink-wraps the rbx save after the test and its skip path is a bare `add rsp,0x28; ret`. With pMemory read into a
local before the allocator call (needed: original loads it into rbx before the call) MSVC emits the right body plus a dead
5-byte `mov rbx,[rsp+0x20]` block before the shared epilogue (57 vs 52). Reading pMemory inline after the call gives push rbx
and 46 bytes. Tried: early return vs if-block, member function, C++14/17, unsigned top-bit test as in the verified
0x1415AEB00 siblings, a named allocator local. Idea not tried: a helper taking (pMemory) inlined, or the field read through
an inline accessor.
