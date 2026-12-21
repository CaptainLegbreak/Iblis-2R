
## 2r-whbo (claude), 2026-12-21 03:49:54Z

2r-whbo: range ctor (squares of two floats, the second also scaled by the constant at 0x141822610, index -1, flag
false). Writing the stores in the order nIndex, bSet, fMax^2, scaled, fMin^2 leaves one swap: the original puts
`mulss xmm1,xmm1` before `mov byte [rcx+0x10],0`; ours after (8 bytes differ). Locals for the squares and a real
ctor with an init list did not help.
