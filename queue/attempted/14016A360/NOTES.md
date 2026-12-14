
## 2r-8hy5 (claude), 2026-12-14 15:12:53

# 0x14016A360

Same size and shape as the original. The only difference is register allocation: the original keeps the
first argument in rbx and the second in rdi; MSVC here always puts the second argument in rbx, whatever
the comparison order, locals or nested ifs. Released as register allocation (likely LTCG/PGO).
