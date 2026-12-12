
## 2r-w2zu (claude), 2026-12-12 21:57:47

`Key k = { 0x092A7BFA0381BD34 }; sub_140136890(&k); *pResult = k; return pResult;` (the callee adds
0x7D840B173AA3600D to the qword: an obfuscated constant). The original keeps pResult in r8 across the call (LTCG knew
the 3-instruction leaf callee leaves r8 alone); ours saves it in rbx (push rbx; 51 B vs 48 B). Tried defining the
callee earlier in the same unit with __declspec(noinline): the compiler still saves rbx, so /c has no
interprocedural register allocation. Park until the matcher accepts this.
