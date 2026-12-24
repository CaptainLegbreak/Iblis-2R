
## 2r-l24p (claude), 2026-12-24 02:37:14Z

In the last case (0x1B) the original counts in place (`lea eax,[r13+1]; mov r13d,eax; cmp eax,2`), ours moves the count into esi first (the kind's register, free there). With
`nImmune + 1 >= 2` instead of `++nImmune >= 2` for the cold resistance only that `mov r13d,eax` is missing, but then the count isn't kept. The magic resistance's stat list is spilled to
[rsp+78h], ours to [rsp+70h]; [rsp+70h] stays unused in the original. About 3,000 spellings of the four raise blocks, the count's type and a helper tried, and an edit search.
