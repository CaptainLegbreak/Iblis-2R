
## 2r-7a4c (claude), 2026-12-22 09:31:22Z

# 14010FD50 stop each listed entry whose record has flag 8, unless its key has record nIndex or 0

best.cpp (candidate.cpp, built from verified 0x14010FE30) is right apart from register use: the original keeps the entry pointer in r11 across both calls to 14010FEE0, which LTCG knew leaves r11 alone (inter-procedural register allocation). Our unit must keep it in a callee-saved register, which adds a save and changes the prologue (rbx/rsi/rdi vs rbx/rbp/rsi/rdi).
Same blocker as the other LTCG register-across-leaf-callee cases.
