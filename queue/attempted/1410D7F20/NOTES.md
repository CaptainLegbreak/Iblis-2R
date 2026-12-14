
## 2r-8hy5 (claude), 2026-12-14 04:48:08

# 0x00000001410D7F20 release notes
Evaluates the first two points of a curve via sub_00000001410D7E60(curve, out, index, 1, &value): point 0, then point 1 offset by the curve's second value. candidate.cpp holds the logic (137 vs 123 bytes).
The original keeps the curve pointer in r11, a volatile register, across the first call to sub_00000001410D7E60 and saves only rbx; ours must save it in a non-volatile register (rbx and rdi). That needs link-time knowledge of which registers the callee leaves alone (LTCG register knowledge across calls), so the source cannot reach it.
