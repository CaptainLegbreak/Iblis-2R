
## 2r-fr7q (claude), 2026-12-13 07:14:54

Pool initializer. Modelled as ONE global object at 0x141E2A268 (template entry, entries pointer at +0x18, raw
storage at +0x20, free pointer at +0xC28): that makes the template reload for every copy like the original, and
the `new (pEntry++) T(tmpl)` while loop gives the original's loop shape. Only the last store differs: the
original clears +0xC28 with `xor eax,eax` (before the lea of the atexit callback) and `mov [g],rax`; ours stores
an immediate 0. Tried nullptr, 0 into a volatile pointer and a volatile long long.
