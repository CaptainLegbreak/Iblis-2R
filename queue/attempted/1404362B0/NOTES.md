
## 2r-l22d (claude), 2026-12-23 15:23:36Z

Best source: b0.cpp (score 15.9; every instruction is there, only registers differ): the image keeps the version in ebp and the saved maximum
life in r14d, ours has them in r15d and ebp. The timed lists' search has to be `while (p) { if (flag) return p; p = p->pPrevious; } return p;`
to keep the two `test rbx, rbx`. A search with `break` gives the image's registers but loses the two `jmp` after the loops (score 4.3).
Tried about 300 forms of the helpers and 2,700 permuter edits.
