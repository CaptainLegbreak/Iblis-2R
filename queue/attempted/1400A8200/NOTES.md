
## 2r-5d28 (claude), 2026-12-12 22:12:57

# sub_1400A8200

Closest: same size (53 bytes) with the second argument of sub_7CEAA0 declared int and an if/else calling it with 1 or 0, which gives the original's `je; mov edx,1; jmp; xor edx,edx` shape. A bool parameter gives `mov dl,1`; a ternary or `!= 0` gives setne.

Remaining difference is scheduling only: the original loads *pValue into ecx and tests it before the store to g_E168C4 and the load of g_E15E38; we load into eax and store, load, then test. Tried: a local for the value, a bool local, reading the global back, the store inside both branches, a local for the object pointer. None moved the test earlier. Probably LTCG scheduling.
