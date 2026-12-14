
## 2r-8hy5 (claude), 2026-12-14 14:16:19

# 140B2F7A0 (released)

Delete helper: alloc = sub_140B2F0D0(); if (p) { set vtable; free impl->pItems-8 and impl; alloc->Free(p); }.
Logic matches; the original keeps the allocator in rsi and pItems in rbp, our compile uses r14 and rsi
(136 vs 134 bytes). Tried inline destroy helpers and re-reading pItems; no change in allocation.
Family: register allocation.
