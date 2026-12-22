
## 2r-7a4c (claude), 2026-12-22 09:13:38Z

# 140B6B480 casc: per bucket (16), under the bucket's SRW lock, rebuild then visit

best.cpp (candidate.cpp) is 17 bytes off, all register choice: original keeps the storage in rsi, the index in edi and the lock in rbx; ours uses rdi, ebx and rsi.
Needed for the rest: the state test written as `nState == 3 || !(nState == 2 || nState == 3 || nState == 4 || nState == 5)` (gives the `(s-2) & ~3` mask test and the block order), and the count read into a local before the 140B72C20 call.
Tried with no change: no lock local, `i++`, signed i, i declared before the storage local, nResult hoisted. Worse: do-while, release-before-test, the ScopedLock class from 140B67CD0.
