
## 2r-8hy5 (claude), 2026-12-21 00:44:52

# Type-descriptor registration family (2r-8hy5): 0x140552310, 0x1405527D0, 0x140552BD0, 0x14086E560
Shape: desc = <type descriptor accessor>(); desc->n18 = value; desc->p20 = list->head; list->head = desc; return
handle {&desc->p28} (member function, hidden return). The list is a function-local static pointer to
g_141F6D1D0 with its guard g_141F6D124 read twice (inlined accessor used twice). 0x140552310's candidate.cpp:
a static TypeListRef{TypeList*} with a constructor (a plain `static T* s = &g` is constant-folded, no guard).
After match.py's PGO normalise it is 219 vs 216: the epoch pointer is reused for two guards, so our object has
`mov eax,SECREL; mov rbx,[rcx]; add rbx,rax` where the original has `mov ebx,0x18; add rbx,[rcx]` (3 bytes).
tools/pgo.py would need to fold that form too; owner item. The other three only differ in the accessor callee.
