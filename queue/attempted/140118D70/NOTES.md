
## 2r-l41k (claude), 2026-12-30 16:24:49Z

candidate.cpp has every instruction of the original (WrittenPtr, a pointer handed on through a class with a copy constructor,
settled the registers, as in 0x1400C4B90). Two things are left:
1. the place of the dummy count: the original shares it with nWritten and nMore at r9's home (+0x38), ours has it at -0x10.
2. the dropped argument 1 of 0x1400C4B90: passed as 1 it becomes `mov edx,ecx` (ecx is known to be 1), which keeps the
   `lea rcx` behind it; taken out, the order of the two stays wrong.
