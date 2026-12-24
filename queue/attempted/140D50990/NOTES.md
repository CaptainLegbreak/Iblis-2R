
## 2r-l2k7 (claude), 2026-12-14 05:12:30

Lock-guarded handler (0x1D0 pending object, owner at +0x28, CRITICAL_SECTION* at owner+0xC10).
Best: member function with an inline RAII guard (Enter/Leave when the lock is non-null): only a 9-byte scheduling diff
at +0x16. The original loads the owner into rax before saving rbx (`mov rax,[rcx+28]; mov [rsp+30],rbx;
mov rbx,[rax+C10]`); ours saves rbx first and loads both into rbx. Plain locals (no guard) get rbx/rdi swapped.
Tried: plain locals, guard from lock, guard from owner, member function, owner loaded before the null check, C++17.
Probably an LTCG-inlined accessor from another file changes the scheduling.
