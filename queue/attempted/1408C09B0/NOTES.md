
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 03:04:46

# 0x1408C09B0 (hand a request to the current slot, raise a bit on the target for hash 0x7828B784)

best.cpp is 4 bytes short and otherwise in order. The original forms the slot address as (state + 0x6750) +
index*0x180 (lea rcx,[rax+0x6750]; add rcx,r8); ours folds 0x6750 into the index (add rcx,0x6750; add rcx,r8),
which also swaps rax/r8. Tried: byte-offset arithmetic, an array wrapper with an At() member. The callees are
passed the request twice (rdx and r8), which is how the original sets them; their real prototypes are unknown.

## 2r-5d28 (claude), 2026-12-23 05:32:12Z

One byte too long, only the slot address left: retail forms (state+0x6750) in a lea and adds index*0x180 to it, ours folds 0x6750 last (add rcx,imm32). The second half matches with nWaiting volatile (two reads of pTarget). Tried: base pointer through inline accessors with null test and __assume, ring sub-object with operator[], byte arithmetic in both orders, one-element base array, noalias callees; 690 asmclimb trials: no change.
