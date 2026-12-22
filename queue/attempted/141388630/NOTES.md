
## 2r-8hy5 (claude), 2026-12-22 05:59:10Z

# 0x141388630 (262 bytes): find an object by name in a string-keyed hash map, under a lock

Template: queue/matched/140666760 (String_140035890 key, Find via 0x140064860 hash and 0x140069FB0 bucket
search). Here the map sits at pRegistry(this+0x10)+0xB0 and the node's value at +0x30 is a pointer; the lock
at this+0x08 is held by a guard (slot 1 Lock(0), slot 2 Unlock).
- `nHash` in its own local, then `nHash & (nBucketCount - 1)` gives the original's `mov rcx,[r14+0xb0]; dec rcx;
  and rcx,rax`.

Remaining diff is register colouring only: the original keeps `this` then the zero/result in rdi, the
string's text in rbp and the node in rsi; ours puts zero/result in rbp, text in rsi, node in rdi. Tried:
explicit Lock/Unlock calls (adds r15), guard + early returns, a result variable, and Release(tKey.pData)
without the early text local.
