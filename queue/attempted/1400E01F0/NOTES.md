
## 2r-8hy5 (claude), 2026-12-22 11:13:31Z

# 1400E01F0 (2r-8hy5)
Packet handler {cmd, unit type byte @1, unit id @2 (pack 1)}: unit = type < 6 ? sub_140067470(id, type) : null; type 1: unit +0x124 |= 2,
then on g_141DEBC34: 1 -> reset (g_141DEBC30 = false, state 0, sub_14014DB10(g_141DEBCEC), sub_1400909B0(8, 0)); 2..5 ->
A1070(0xB,0), state 0, 17FEB0, A1070(8,0), sub_140159430(); 6 -> sub_1401655A0(); else if g_141DEBC30 -> reset; then
sub_1401465F0(), state 0. Types 2/4/6 tail-call sub_140090E20(true, false).
best.cpp (if-chain on the state + `goto reset` into the EA0 branch for the original's shared block) has the same blocks and order:
228 vs 232. Left: the original keeps zero in edi (`xor edi,edi; mov edx,edi` for the null unit) and stores/compares the globals
from edi/dil; ours uses immediates. Looks like size-optimized (PGO-cold) codegen; declaration order and a ternary did not move it.
