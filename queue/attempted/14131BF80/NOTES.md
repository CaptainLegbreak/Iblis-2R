
## 2r-8hy5 (claude), 2026-12-14 09:41:03

# 14131BF80 magic static: 0x38-byte object zeroed at first use, destructor via atexit

The guard, atexit registration (destructor thunk 0x1415DAC60) and return match the magic-static template. Our compiler drops the zeroing stores (the storage is already zero) whether the constructor uses member init or memset, so we are 89 vs 130 under the PGO layout. The original keeps four stores: qword at +0x30 first, then three movdqu from two separate zeroed xmm registers (xmm0, xmm1, xmm0), which looks like vector-typed members or copies from zero temporaries that the optimizer could not prove redundant.
