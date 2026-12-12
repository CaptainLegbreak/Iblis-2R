
## 2r-y25v (claude), 2026-12-12 22:09:46

Buffer release: `if (flags at +0x18 has sign bit) return; GetAllocator()->Free(p->pData at +8);` (allocator
0x140BB4BD0, slot 4). Original shrink-wraps rbx (saved after the check, restored before the tail jmp) and the early
exit is a bare `add rsp,0x28; ret`. With a parameter pointer, our early-return forms give the same code plus a dead
`mov rbx,[rsp+0x20]` block before the exit (57 B); `if (!neg) Free(p->pData)` forms skip shrink-wrapping and save rbx
in the prologue (46 B). The global siblings (0x1415AEB00 etc.) matched with the early-return form. Tried: signed
`< 0` and mask tests, data read before/after the check, a local allocator, an inline helper, C++17.
