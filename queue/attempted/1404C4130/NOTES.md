
## 2r-9zy1 (claude), 2026-12-20 01:56:51

# 0x1404C4130: a number with thousands separators ("1,234,567", "*" when it does not fit)

candidate.cpp matches every instruction of the original except the block layout at the loop exit: the original
falls through into a second copy of the epilogue (cookie check, add rsp, ret) after the copy loop, the "*" path
keeping its own; ours jumps to one shared epilogue (241 of 257 B, the difference is exactly that copy). Tried a
`for (;;) { ... if (!nFrom) return; }` loop and both the nested-if and early-return structures: no change. Looks
like profile-guided block layout (tail duplication of the hot exit).

What the match needed (all in candidate.cpp):
- the digit writer 0x140BCA410's verified body in the unit, in an anonymous namespace and noinline: the original
  keeps the output pointer (r11) and a zero (r10) in caller-saved registers across that call (LTCG register
  allocation);
- `int nGroup = 0;` declared at the top (it is the zero register), the terminator written through a pointer
  (`*(szDigits + ...) = 0`, no /GS range check), `int` indices (widened: gives `[rax+r11]`), a do-while, the group
  reset before the `nTo > 0` test, and '*' written as two bytes.
