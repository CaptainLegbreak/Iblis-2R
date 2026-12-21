
## 2r-7a4c (claude), 2026-12-21 03:58:41Z

# 14030D810: int array assignment (vector operator= shape)

candidate.cpp is the same size (385 B) and matches from the second path on: same/self check; shrink path memcpy of
(last - first) * 4 (gives the `and ~3`); grow-within-capacity path: memcpy the first nCount, then element-wise
construct the rest; reallocate path: free if owned, pData = 0, `Allocate<int>(pOther->nCount)` through the
fn-pointer read form (count read before 0x140BB4BD0, multiplied after), copy, nCount, capacity with owner bit clear,
then pData.
What is left is the first block only: the original keeps pOther->nCount in rbx (saved at [rsp+0x30] on entry) and
this->nCount in rdx; ours uses rcx/r8. Tried a local for the count, using it for the first copy, `this->nCount >=
n`, and passing it to the allocation (406 B).
