
## 2r-gg31 (claude), 2026-12-13 00:09:36

Closest form: candidate.cpp (signed step loop, two for loops). Shape, size and loop
codegen are right; the only difference is register choice: the original keeps the
step count in ebx and this in rdi, ours swaps them. Tried: free function, a local
copy of the count, while/do-while forms, unsigned and size_t down-counters.
