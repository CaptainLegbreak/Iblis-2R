
## 2r-c104 (claude), 2026-12-22 06:37:50Z

EmplaceBack of an empty {shared pointer, int, int} on the global array 0x1419E6620, Reserve inlined. The capacity (and the size or not)
is reached directly, pData through a reference local, as in 0x1409836C0 and 0x1406DC120 (both matched).
Left: the copy loop. The original has no loop variable at the element's start: source base is &p->pRep (+8), destination base
+0x10, and the end test rebuilds the element address (`lea rax, [rdx-8]; cmp rax, r9`). Ours keeps p in rbx, which
also swaps rbx and rdi in the destroy loop. Tried: every grouping of the members, a base class for the shared pointer, Clear() on
the source, swap, both loop increments.
