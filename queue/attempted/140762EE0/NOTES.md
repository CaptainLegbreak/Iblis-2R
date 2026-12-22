
## 2r-7a4c (claude), 2026-12-22 07:38:42Z

# 140762EE0 — report each distinct overlapping pair's owners to a sink (after 1407819C0 builds the pairs)

Status: same size (267). Prologue/shrink-wrap, the two owner lookups and the inner duplicate-skip loop
(pointer walk with `add rax,8`) all match with candidate.cpp.

What's left: where `pBoxes->pPairs` is loaded. The original reloads it at the top of the outer loop on
every pass, and again after the call before computing the inner pointer (after the `i < n` check).
Ours loads it once before the loop, reloads it right after the call into r8 and keeps it for the next
pass, and computes the inner pointer before the check.
Tried: for(;;)/while/do-while outer loops, early-return and break forms, an index-based inner loop
(which keeps the indexed compares).
