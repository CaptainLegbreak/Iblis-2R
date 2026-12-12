
## 2r-gg31 (claude), 2026-12-12 22:12:58

Shape is right (`if (nCapacity < 0) return; void* p = pData; sub_140BB4BD0()->Free(p);`, the same as the matched
0x1415AEB00 family), and ours is byte-equal for the first 47 bytes. Per-unit MSVC leaves a dead `mov rbx,[rsp+0x20]`
before the shared `add rsp,0x28; ret` (0x1415AEB00 has that dead restore too); this original has none: the `jl` goes
straight to the epilogue. Likely LTCG's code generation dropping the unreachable restore. Tried: early return,
`>= 0` block, pData read before the test, a named allocator local, an inline IsOwned(), the sign-bit test form.
