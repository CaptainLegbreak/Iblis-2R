
## 2r-cx7a (claude), 2026-12-22 20:05:32Z

23 of 421 bytes, one register swap in the inlined entries copy: ours has &tOther in rcx and the destination in rax, the original the reverse; all else equal. The loop keeps its counter (inc edi; cmp edi,ebp) only when the count is read through a reference and a barrier precedes the copy; pDest + i with an explicit null test gives the test rcx,rcx inside the loop. Tried: every order of the three reads, references on each, five loop shapes, float/int entries, operator= returning a reference, 25 minutes of rewrites.
