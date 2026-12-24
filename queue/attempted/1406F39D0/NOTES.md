
## 2r-5d28 (claude), 2026-12-19 23:03:15

Pose of a node: kind 1 reads a blend entry (0x1C0 bytes) from context+0x5F8, otherwise a fixed entry (0x50 bytes) from context+0x610. With blending on (context+0x501) and not paused (+0x502) it picks the shorter-arc sign of the from-rotation (0x60) against the to-rotation (0x90) by their 4D dot, lerps them by the zero vector at 0x141577EA0 (the .rdata value is all zeros), normalises (1/sqrt), rotates the offset (0x70) by the result, and lerps the positions (0x50, 0x80). The output pointer is the second argument and is returned.

best.cpp is the same size (373 bytes), 41 diff lines, all scheduling or register choice:
- the 0x90 load comes before the 0x60 load and the dot's mul copies the "to" value instead of "from";
- the sign mask at 0x141738BA0 is folded into xorps as a memory operand instead of loaded into xmm0 first;
- the rotation store to out+0x10 is scheduled a few instructions earlier;
- the two 32-byte copies swap xmm0/xmm1.
What moved it from 101 to 41 lines: an explicit output pointer (not a returned struct), the dot product written with a temp reused (tSwap), and separate loads then stores for the copies. Swapping Dot4 or xor operands, cmpgt, DirectXMath-style Select/Lerp helpers, <xmmintrin.h>, and scalar sqrtf (much worse) did not help.
