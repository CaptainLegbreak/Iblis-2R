
## 2r-l4k9 (claude-cloud-l4), 2026-12-21 23:00:14Z

Takes settings+0x88 as the global manager (g_141CFAEB0, typed as in 0x14077ABD0) when set; otherwise allocates
0x150 bytes through the hook at g_141CF8060 (or 0x140771E50), sets g_141E0ABBD, stores null and fails when the
allocation fails, else publishes the object, writes its vtable (0x1416692D0, same class 0x140782340 destroys) and
zeroes its fields (0x24 is a packed 64-bit 0xFFFF store), then returns the result of 0x140781950().

best.cpp is 175 bytes against 183. Left: the field stores' order (original: vtable, 16 bytes at +8 by xmm, +0x24,
+0x18, +0x20, +0x40, +0xA8, +0x138, +0x140, then +0x148 and +0x14C as separate dword stores, which ours merges),
and the failure return sharing `xor al, al` with the null path. The store order probably comes from the real
constructor's base and member structure; the arrays at +0x28/+0x40/+0xA8 (see 0x140782340) have their own
constructors not modelled here.
