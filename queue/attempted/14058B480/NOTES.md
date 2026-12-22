
## 2r-l11q (claude), 2026-12-22 07:45:49Z

Same size, 16 bytes differ, all one register swap at the top: the original keeps pOwner in rbx and &pRequest->tRequest
in rdi (saved at [rsp+0x2B8]); ours has them the other way round, and `xor ebx, ebx` one instruction earlier. Everything
from +0x6B on is equal. What fixed the rest: C++14 (not 17), the pool read into a local before the closure is built, and
Set() that sets n2B, makes its own copy of the callable and passes that on.
No effect on the swap: references instead of pointers, __restrict on either or both, a member function, a local for the
request reference, building the closure as a named local, the owner copied by init list / re-read / through accessors /
refcount first, inline dispatch helpers (with everything __forceinline), const or by-value closure parameters.
Changes size: if/else or switch instead of the early return (504), struct copy of the owner pair (499).
