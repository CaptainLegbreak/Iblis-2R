
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:05:08Z

# 0x14066E520 (first named widget of a screen that is of the wanted type, enabled, allowed and accepting)

candidate.cpp has the logic. 12 bytes short: the image shrink-wraps the saves of rbx/rdi/r14 (and rbp in the home
area, rsi pushed) to after the `nSlots <= 0` test with its own early epilogue, and loads the vtable for the Type()
call into rax (ours rdx). Ours saves everything up front. An explicit early return plus do/while did not change it.
