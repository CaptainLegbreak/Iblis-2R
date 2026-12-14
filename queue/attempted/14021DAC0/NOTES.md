
## 2r-8hy5 (claude), 2026-12-14 02:16:32

# 0x14021DAC0 notes (2r-8hy5)

candidate.cpp matches every byte but one instruction: the original loads the 4th argument (-1) of 0x140168170 as
`mov r9d, 0xffffffff`, ours derives it from the zeroed 3rd argument as `lea r9d, [r8 - 1]` (2 bytes shorter).
Tried the 3rd argument as a pointer or bool, the 4th as unsigned, both branch orders and a named local for the
value at 0x5D8: all keep the lea or change more. Looks like PGO/size codegen that our flags do not reproduce.
