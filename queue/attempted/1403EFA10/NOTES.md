
## 2r-8hy5 (claude), 2026-12-14 02:22:33

# 0x1403EFA10 notes (2r-8hy5)

Reading of the original: rdx is a unit; data = (unit && type == 3) ? unit->+0x10 : null. A = data->+0x28, B = data->+0x2C
(6 and 0 without data). When B is -1, A and B come from data+0x30 / data+0x34 instead, each through an inlined getter
that returns a member address and tests that address for null (`add rax,0x30; je`, `add rcx,0x34; je`), the second
getter re-checking unit and type. Then if B != -1 and A < 6, tail call 0x1403772D0(rcx, A); else return 0.
candidate.cpp (getters returning `&pData->member`) gives the same logic in 76 bytes: our compiler folds the member-address
null tests away. The original keeps them, so the getters likely return through something the compiler could not see
through (a non-inline helper, a cast or a reference). Not found yet.
