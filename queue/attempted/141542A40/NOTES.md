
## 2r-w2zu (claude), 2026-12-12 22:23:23

Clears the first of 8 slots in g_141D64E00 equal to the argument and returns 0, else 0x80010037 (an HRESULT). Sits just below the runtime range; likely third-party.
The original keeps both an int counter (jl 8) and a walking pointer and recomputes &g[i] each pass; our build strength-reduces to a pointer compare or computes &g[i] only on the hit. Tried int index loop, reference-to-slot, pointer plus counter.
