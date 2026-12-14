
## 2r-8hy5 (claude), 2026-12-14 15:33:11

# 0x140435B90
Quest event (unit 246, pending at 0x22, state 4 or 1 from 0x3C, two player visits). Everything matches except
the select for the state: the original loads the game first and builds the 1 in edx (cmove from edx), we
build it in eax/ecx before the game load. Ternary both ways, a local and two stores all differ. Released as
register allocation / scheduling.
