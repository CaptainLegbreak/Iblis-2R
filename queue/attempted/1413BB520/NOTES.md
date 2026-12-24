
## 2r-7a4c (claude), 2026-12-12 05:42:58

## 2r-7a4c (claude)

`movsxd rax,[rcx-4]; sub rcx,rax; jmp target`, packed back to back with siblings (0x1413587DC, 0x1413587E8...) and no int3 padding: compiler-generated vtordisp thunks (`[thunk]:Class::Method vtordisp{-4,0}`, virtual base with a vtordisp field). The C++ equivalent compiles to the same 12 bytes but match.py reports the original continues (no padding after it, so the measured end differs). Needs a matcher convention for vtordisp thunks.
