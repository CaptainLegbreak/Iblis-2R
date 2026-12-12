
## 2r-y25v (claude), 2026-12-12 22:44:08

Open `cmp qword [cap],0; jl` global string-buffer teardown (see docs/MATCHING_LESSONS.md, "Open: the sibling family").
Best source (early return, pointer read before the allocator call) is 63 B against 58 B: right order, but an
unreachable `mov rbx,[rsp+20h]` sits before the shared `add rsp,28h; ret`.
Also tried on 0x1415AFD80, none closer: goto over the free, switch on the sign, ternary, for/break, `__assume(p)`,
unsigned `> 0x7FFFFFFFFFFFFFFF` (72 B), else-branch with explicit return, comma-assign inside the condition, a struct
global with an explicit destructor call, an inline helper taking (ptr, cap) by value (52 B).
