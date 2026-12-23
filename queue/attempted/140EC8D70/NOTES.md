## round_twins_wide3 g141 (2r-twin2)

Twin of 140EC9020; original adds mulss xmm7,[rip+const] (extra float scale) before the SSE clamp loop and tail-calls 0x140ED2F00 at edx==0xc. Scalar best source (150B vs 365B original); exact vector schedule not reproduced.
