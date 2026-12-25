
## 2r-l38k (claude), 2026-12-25 05:45:37Z

0x1400A7020 (2r-l38k): the logic is right: life, mana and stamina (stats 6, 8, 10) and the two chosen skills with their owners.
Open: the original stores the zero of mana and of stamina in each failing branch (mov [rbx+8],edi / jmp) and loads the next stat list
before it stores life; our compiler does this for mana only (SetTwo) and merges the stores of stamina. Once stamina's
stores stay apart the registers (state in rbx, zero in edi) should follow; with SetTwo and SetStatDirect they already do.
