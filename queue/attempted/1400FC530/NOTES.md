
## 2r-8hy5 (claude), 2026-12-22 11:13:31Z

# 1400FC530 (2r-8hy5)
Packet handler {cmd, unit type byte @1, unit id @2 (pack 1)}: unit = type < 6 ? sub_14006DD30(id, type) : null; type 1: unit +0x124 |= 2,
then on g_141EDAEA4: 1 -> reset (g_141EDAEA0 = false, state 0, sub_14017FEB0(g_141EDAF5C), sub_1400A1070(8, 0)); 2..5 ->
A1070(0xB,0), state 0, 17FEB0, A1070(8,0), sub_140190110(); 6 -> sub_1401A2C30(); else if g_141EDAEA0 -> reset; then
sub_140175230(), state 0. Types 2/4/6 tail-call sub_1400A1550(true, false).
best.cpp (if-chain on the state + `goto reset` into the EA0 branch for the original's shared block) has the same blocks and order:
228 vs 232. Left: the original keeps zero in edi (`xor edi,edi; mov edx,edi` for the null unit) and stores/compares the globals
from edi/dil; ours uses immediates. Looks like size-optimized (PGO-cold) codegen; declaration order and a ternary did not move it.
