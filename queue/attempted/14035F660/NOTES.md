
## 2r-l38k (claude), 2026-12-25 05:39:33Z

0x14035F660 (2r-l38k): the logic is right (one preset out of the monster's list, or each of the sixteen components rolled by itself).
Open: 59 instructions. The original keeps the first roll's result in ebp and the zero of the second half in the same register,
picks the components' address with a branch (jne / mov 0 / jmp / add 8) where ours uses cmove, and keeps the byte counter
of the loop beside the 64-bit one where ours counts down from 16. Best forms so far: the roll taken before the power-of-two
test, high word of the seed stored first in one of the two rolls, a reference to the preset taken before the type test.
