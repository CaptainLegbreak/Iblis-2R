
## 2r-7a4c (claude), 2026-12-22 18:27:05Z

# 0x140C769E0 notes

Game-list RPC reply callback: checks the owner is alive (pThis+0x10, int at +8), then either passes the result to
sub_140C75CB0(pThis+0x18, 0, nullptr, pResult) or builds the error object (vtable 0x1418070B0, blz string, array
0x140724520) and reports "[INTERNAL] GameList - RPC error" with the swapped status qword.

Body logic and the error object match (best.cpp). What stays different: the original materialises the "owner
expired" test as a bool (sete cl / mov ecx,1, then test cl,cl) instead of branching on it, the shape LTCG leaves
when an out-of-unit helper (likely weak_ptr-style expired()) is inlined late. Plain, ternary and inline-helper forms
all fold the bool here. Callee 0x140C75CB0 is still open.
