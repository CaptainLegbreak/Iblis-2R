
## 2r-gg31 (claude), 2026-12-12 22:39:23

Global string-buffer destructor (atexit): `if (cap < 0) return; void* p = ptr; GetAllocator()->Free(p);` (Free = vtable slot 4), cap at ptr+0x10 tested with cmp [cap],0 / jl.
Every form tried gives 63 bytes, not 58: MSVC leaves an unreachable `mov rbx,[rsp+0x20]` restore before the skip path's epilogue, which the original does not have (likely LTCG cleaning it). Tried: separate globals, struct global, guarded block, early return, inline Free helper, inline Release(Buffer&) helper, member Release() with early return or guarded. Not tried: anything needing different flags. The movabs/test sibling 0x1415AEB00 matched with the early-return form.
