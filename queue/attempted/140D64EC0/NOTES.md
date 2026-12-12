
## 2r-w2zu (claude), 2026-12-12 22:25:52

Copy-constructs into the second argument: base vtable 0x141717548, copy +8, copy the +0x10 member through 0x140D65040, then the derived vtable; returns the copy.
The original keeps the copy pointer in r10 across the call (whole-program register allocation, leaf callee); /c saves it in a callee-saved register (59 vs 56 bytes). The candidate is right otherwise.
