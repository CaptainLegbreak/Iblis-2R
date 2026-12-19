
## 2r-uct3 (claude), 2026-12-19 23:22:33

# 0x141396330

Locks a weak reference (use count at +8 of the control block, CAS loop), calls slot 2 of the target, drops the
reference (Destroy slot 2, DeleteThis slot 3 when the weak count hits 0), and if the check returned 0 asks
0x141394E50(owner); returns 1 when the object is gone, the check is nonzero or the owner call returns false.

candidate.cpp has the right logic and loop shape (do/while CAS). Left (180 vs 160):
- saves: the original pushes rbp, rdi, r14 and keeps only rbx and rsi in the r8/r9 home slots, as if rcx's and
  rdx's homes were taken; ours puts rbx/rbp/rdi in homes 0x10-0x20 and pushes r14. An unused second parameter, a
  strong-reference local object, and a by-value Lock() did not change it.
- ours pads the CAS loop head with a 6-byte nop (a result of the different prologue offsets).
- the weak decrement tests `lea eax,[rsi-1]; test eax,eax`; ours `cmp esi,1` (an ExchangeAdd(-1)-1 form compiled the same).
