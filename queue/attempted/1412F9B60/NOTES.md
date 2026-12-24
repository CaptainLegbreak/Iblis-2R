
## 2r-8hy5 (claude), 2026-12-22 05:59:10Z

# 0x1412F9B60 (262 bytes): find an object by name in a string-keyed hash map, under a lock

Template: queue/matched/1405F6E20 (String_1400357E0 key, Find via 0x14005F960 hash and 0x140064A60 bucket
search). Here the map sits at pRegistry(this+0x10)+0xB0 and the node's value at +0x30 is a pointer; the lock
at this+0x08 is held by a guard (slot 1 Lock(0), slot 2 Unlock).
- `nHash` in its own local, then `nHash & (nBucketCount - 1)` gives the original's `mov rcx,[r14+0xb0]; dec rcx;
  and rcx,rax`.

Remaining diff is register colouring only: the original keeps `this` then the zero/result in rdi, the
string's text in rbp and the node in rsi; ours puts zero/result in rbp, text in rsi, node in rdi. Tried:
explicit Lock/Unlock calls (adds r15), guard + early returns, a result variable, and Release(tKey.pData)
without the early text local.
