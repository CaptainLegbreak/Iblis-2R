
## 2r-l40k (claude), 2026-12-24 03:39:46Z

# 0x140953FD0 (2r-l40k): fills an output with views of a row block

best.cpp: 9 bytes off, all in the 0x10 view (pOutput+0x10 = {views data, views count, 0x10}). The original loads
the count into ecx before it stores the pointer into the stack temporary; ours stores the pointer first and reuses
eax. The last view (+0x28, kind 0x18) matched once it was written as a member Set() on the view. asmclimb gets to
EQUAL only by putting an empty `for (int nOnce = 1; nOnce; --nOnce) {}` at the top of MakeView, so the real helper
is probably shaped differently (maybe a constructor chain in the views' own type). Tried: ctor, Set-based MakeView,
locals, a struct copy of the array, a ListView(const&) helper, __forceinline.
