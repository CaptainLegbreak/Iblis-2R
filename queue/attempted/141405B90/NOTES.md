
## 2r-whbo (claude), 2026-12-21 03:32:07Z

2r-whbo (make-shared family): candidate.cpp gets every store in the original's order (block ctor with
`volatile long` counts and a volatile vptr, object vptr through a base holding it, string ctor ending in `pData[0] = 0`,
Block with an empty user ctor so `new (p) Block()` does no zeroing, `p ? new (p) Block() : nullptr`). Left (3 bytes):
the original copies the allocation into rcx before the null test (`mov rcx,rax; test rax,rax`, null path `mov rcx,rdx`)
and builds the block through rcx; ours keeps it in rax. Value-initialising a Block without a ctor gives the rcx copy
but adds zero stores. A placement new without the ternary drops the null test entirely.
