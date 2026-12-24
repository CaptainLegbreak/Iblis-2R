
## 2r-7a4c (claude), 2026-12-22 18:27:05Z

# 0x140BFB450 notes

Game-list RPC reply callback: checks the owner is alive (pThis+0x10, int at +8), then either passes the result to
sub_140BFA720(pThis+0x18, 0, nullptr, pResult) or builds the error object (vtable 0x14171A148, blz string, array
0x1406B4820) and reports "[INTERNAL] GameList - RPC error" with the swapped status qword.

Body logic and the error object match (best.cpp). What stays different: the original materialises the "owner
expired" test as a bool (sete cl / mov ecx,1, then test cl,cl) instead of branching on it, the shape LTCG leaves
when an out-of-unit helper (likely weak_ptr-style expired()) is inlined late. Plain, ternary and inline-helper forms
all fold the bool here. Callee 0x140BFA720 is still open.
