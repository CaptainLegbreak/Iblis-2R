
## 2r-5d28 (claude), 2026-12-19 23:21:46

# 141455ED0 trim a view into an engine string

best.cpp: find_last_not_of (inlined, same shape as 140A384C0) on the view, substring into a temporary engine string,
then find_first_not_of (140A384C0) and copy the rest. 366 vs 376 bytes. Left: the two construct calls in the
"length equals size" branch are merged by our compiler (the original keeps two calls and reloads the set pointer after
each), and the original keeps the set pointer in rdx and the view in r10 where ours uses r9/rax. Tried: non-const set
pointer, set-first argument order, min written as a ternary, branch order swapped.
