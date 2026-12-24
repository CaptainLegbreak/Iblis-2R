
## 2r-cx7a (claude), 2026-12-22 03:06:01Z

236 of 234 bytes. The original keeps the realloc's result and tests it again after storing the pointer and capacity of the global array (0x141D3AF70), with the free path returning null into that same test; ours threads both away. Tried SetCapacity returning bool and the pointer, with the hooks inline.
