
## 2r-9ydx (claude), 2026-12-22 08:40:32Z

# 14108B6C0: copy one vertex stream (12-byte positions) into a buffer
Logic certain (candidate.cpp): find the item's key among the stream's keys (not found = g_0000000141D38140), check its type and stride (0 or >= 12),
copy pOut->nCount positions. A temporary Vec3 gives the original's loop. Left: the original saves all five registers at entry and keeps
pOut/nItem/nType in rbx/ebp/r14d with one epilogue; ours shrink-wraps rdi and keeps them in volatile registers. Looks like a call the
original's compiler still saw when allocating registers. memcpy/memmove, helper Find by value or reference and return forms do not bring it back.
