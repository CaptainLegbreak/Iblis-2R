
## 2r-8hy5 (claude), 2026-12-22 09:15:11Z

# 14085FE50: mark dirty every cell of the 18x18 slot table holding a given object, then drop that reference

Best: 265 vs 261 bytes (work/14085FE50/candidate.cpp), modelled on matched 14085FD90 (same slot table and Release).
- The reference is passed by value with a destructor and a user copy ctor (so it arrives by pointer and is
  re-read each iteration). Lock is g_141FA1020 (an SRW lock).
- sub_14085D2E0 (still open) is defined here as a static noinline copy: x = g_141E81160 + cell.x, wrapped into
  0..17 (negative: += 18*(1 - x/18), then %18), same for y with g_141E81164, returns x + 18*y. It leaves r11 alone,
  which is why the loop counter lives in r11 across the call; this fixed the loop registers.

Still different:
1. The bit set: the original is `cdqe; mov edx,1; and al,0x3f; shr r8,6; movzx ecx,al; shl rdx,cl;
   or [rsi+r8*8+8],rdx`; ours becomes load + bts + store. Tried a byte shift count, a mask temp, / and %, and
   std::bitset (adds a range check).
2. i % 18: the original keeps i in eax and subtracts 18*q from it; ours copies i to ecx first.
