
## 2r-w2zu (claude), 2026-12-12 22:57:33

## 2r-w2zu (claude), 2026-12-12

LTCG artifact: the original keeps `this` in r10 across the call to 0x140667600 (it knows that callee leaves r10 alone) and never passes rcx explicitly on the first call. Plain source keeps it in rbx with a push/pop. Body is otherwise: two named lookups stored at +0x1B0/+0x1B8, then tail call 0x140D0FBB0.
