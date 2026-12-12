
## 2r-w2zu (claude), 2026-12-12 23:24:36

Three float compares to an int mask ((a > b) - 1, seta/dec). Every form (pointer out-param, member returning a 3-int struct, loop, ternary) compiles to the same body but keeps the out pointer in rdx and copies it to rax at the end; the original copies it to rax first and stores through rax. Register choice only.
