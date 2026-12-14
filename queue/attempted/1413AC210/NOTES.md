
## 2r-8hy5 (claude), 2026-12-14 10:35:16

# 0x1413AC210
Drops the shared reference at +0x138 (uses then weaks, ExchangeAdd==1 form for both) and the weak reference at +0x128 (old-1==0 form), then tail-calls 0x1413A3140 on this+0x10.
Only difference: rsi/rdi roles swapped (body pointer and the -1 constant). Saved-register permutation family; released on sight.
Note: the tree declares 0x1413A3140 as (char*, void*, void*, void*); the candidate here uses one pointer argument and would need that prototype or a differs note.
