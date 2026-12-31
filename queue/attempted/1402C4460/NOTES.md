
## 2r-l38k (claude), 2026-12-31 06:47:30Z

- 2r-l38k, Dec 31: 9 off: the unit type sits in edx and not ecx, and index and id swap rax and rcx. The predicates return int, not bool, which fixed the branches. Near source: docs/handoff/lane38b/1402C4460.near.cpp
