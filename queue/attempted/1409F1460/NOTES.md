
## 2r-5d28 (claude), 2026-12-19 23:58:20

# 1409F1460

PostScript number to 16.16 fixed point (the FreeType PS_Conv_ToFixed shape): optional sign, integer part via
sub_1409F12B0 with radix#digits, fraction digits through the char table g_141660160, E/e exponent clamped at
+-1000, power-of-ten scaling loops, then a rounded 64-bit divide (FT_DivFix shape, signs moved with 0 - x).

best.cpp is 949 vs 933 bytes and structurally the same: every block, branch, stack slot and the divide's
cmov sequence line up. What remains:
- register allocation: the integer part lands in esi and the divisor in ebx; the original has them swapped
  (integer in ebx, divisor esi = ebx + 1). Declaration order (8 permutations) doesn't move it. A divide helper
  taking long long arguments put the integer in ebx but turns the absolute values into cqo/xor/sub.
- the original clears the underflow flag (xor al, al) only where the exponent paths merge; ours hoists it.
- writing the two integer reads as one inline helper (the library's PS_Conv_ToInt) shrinks the function to
  750 bytes, so the original keeps them as separate inline copies or a different helper shape.
