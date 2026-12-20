
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 03:04:46

# 0x1408C09B0 (hand a request to the current slot, raise a bit on the target for hash 0x7828B784)

best.cpp is 4 bytes short and otherwise in order. The original forms the slot address as (state + 0x6750) +
index*0x180 (lea rcx,[rax+0x6750]; add rcx,r8); ours folds 0x6750 into the index (add rcx,0x6750; add rcx,r8),
which also swaps rax/r8. Tried: byte-offset arithmetic, an array wrapper with an At() member. The callees are
passed the request twice (rdx and r8), which is how the original sets them; their real prototypes are unknown.
