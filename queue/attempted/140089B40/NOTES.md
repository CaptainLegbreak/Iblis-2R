
## 2r-m2zg (claude), 2026-12-22 08:49:12Z

409 bytes against 408; 23 lines off.

Solved here: the `+4` / `-4` pair of the callback check (table 0x141717CC8) stays when `_ReadWriteBarrier()` stands between the
add and the subtract, on a plain local copy (see docs/MATCHING_LESSONS.md). The branch stores, the crash read and the calls match.

Open:
- the copied byte is in r8b and the image base in r9; ours has the byte in cl and the base in r8. Extra unused parameters on
  0x140078490 (the byte third) give both, but then the pair folds and a stray `mov edx,[rsp+60h]` appears.
- the list's address (`lea rcx/r9,[rax+28h]`) is taken once before the search; ours is formed at the call.
- after the search runs out the original tests `cmp r8,rcx; je` again; ours jumps past it.
