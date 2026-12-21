
## 2r-8hy5 (claude), 2026-12-21 03:20:39Z

# 141145AE0 — chained hash table clear (free nodes, values, then bucket array)

Release family: callee's unused `this` not set (LTCG). The call to 141145B90 passes the value in rdx and leaves
rcx untouched; no source can express that, and an uninitialized local costs a saved register (r14/rbp).
Best candidate.cpp: 171 vs 173 bytes; loop shape (held bucket array reloaded after a non-empty bucket) is right.
The original also keeps the bucket array in rax as well as rdi (mov rax,rdi), which comes from the real loop form.
