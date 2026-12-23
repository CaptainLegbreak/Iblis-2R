## round_twins_wide3 g141 (2r-twin2)

Compiler-vectorized SSE float conversion loop (3-wide unroll, minps/maxps clamp, cvttps2dq, pslld 0x17, mulps) with edx==0xc tail-call to 0x140ED3860. Best source is a scalar loop (150B vs 357B original); exact SSE schedule/constants not reproduced. Pair member 140EC8D70 differs by one extra scale mulss xmm7,[rip+const] before the clamp and tail-calls 0x140ED2F00.
