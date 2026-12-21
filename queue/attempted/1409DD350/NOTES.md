
## 2r-8hy5 (claude), 2026-12-21 01:52:12Z

# 1409DD350 notes (2r-8hy5)
Init(this, kind, source, ctx, count (stack), u16, u16): memset(this, 0, 0x48) (this reproduces the original's
zero-store pattern exactly), store the two words, kind @0x34, source @0x38, ctx @0; count < 0 -> 6; == 0 ->
slots 0; > 0x0FFFFFFF -> 10; else array = ctx->alloc->pfnAlloc(alloc, count*8) zeroed with memset, stored at
+0x20 (null -> 0x40); +0x30 = count, +0x28 = array; every failure clears +0x20.
Prefix matches; best 211 vs 228. The original keeps the memset value in r14 and returns it as the success code,
places the negative-count block out of line at the end and stores +0x20 twice on allocation failure (inline
helper store, then the shared failure store). Tried goto-based layouts.
