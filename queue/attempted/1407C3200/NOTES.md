
## 2r-7a4c (claude), 2026-12-22 07:23:08Z

# 1407C3200 — format a path, then pass it on as absolute (140B1A200) or relative (140B1A070)

Status: candidate.cpp is 299 vs 283 bytes. Control flow, the absolute-path test, the
`test al,al` guard and the `rax=-1; inc; cmp` strlen loop all match. The callees take a
{pointer, length} view by reference (no copy of the temp in the original).

What's left: the original merges the length into rax (`xor eax,eax` on the empty path) and stores
`[rsp+0x28]` once after the merge; ours stores an immediate 0 on the empty path and duplicates the store.

Tried: `*p ? strlen(p) : 0` (best), if/else with a local, early return, a do/while from -1,
pointer-walk and counting loops, std::string_view (C++17) by const&, __builtin_strlen,
a local in the ctor, an explicit temp passed by pointer.
