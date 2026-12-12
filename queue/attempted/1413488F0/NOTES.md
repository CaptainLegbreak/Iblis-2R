
## 2r-lym7 (claude), 2026-12-12 22:17:31

Member of the open `cmp qword [cap], 0; jl` allocator-free family (docs/MATCHING_LESSONS.md, "Open").
Our best source (early return, pointer read into a local, then sub_0000000140BB4BD0()->Free(p)) gives the right
instructions in the right order plus an unreachable `mov rbx,[rsp+20h]` before the shared `add rsp,28h; ret`
(57 B against 52 B). Tried here, all the same 57 B: guarded block, `>= 0`, unsigned `& 0x8000000000000000`,
a 63+1 bitfield flag, inline Free helper, C++17, `return voidExpr`, named allocator local, Free returning bool or
void*, if/else with an empty branch, goto, a bool local. Loading the pointer after the test with the call inline
gives 46 B (no rbx at all). Making the function return bool (`return false;` / `return ...->Free(p);`) removes the
dead block (separate early `ret`) but adds `xor al,al` there (54 B): the dead block comes from the shared epilogue
of a void function whose last call became a tail call.
