
## 2r-c104 (claude), 2026-12-20 13:43:22

# 0x1409D61F0 (step an object: +0x1A += +0x62, +0x18 += +0x60, +0x50 += +0x98, add the old +0x1A to each of the +0x60 shorts at +0x78 (auto-vectorised), tail-call 0x1409D6170)

candidate.cpp (int count, int old offset, `n1A += n62; n18 += n60`) has the right vector loop and tail. Left: the
original reads +0x60 twice (once for the count at the top, again after the +0x1A store for the +0x18 add) and keeps
the object in rdx / count in r8; ours reuses the first read (rdx count, r8 object). Something made MSVC think the
+0x1A store may alias +0x60. Tried: arrays for the pairs, a short* into the object, reinterpret_cast {x,y} views,
long long count, read order.
