
## 2r-cx7a (claude), 2026-12-23 19:17:29Z

Closer as C++14 with the error as a union of its two ints and a 64-bit value, tested by the ints and packed from the 64-bit value. Left: the original pushes rbx at entry and moves this into it, keeps the raw error in rax and shifts it again for the packed form; ours reuses the high half in r9. walk 200 s.
