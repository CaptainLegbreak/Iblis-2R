
## 2r-7a4c (claude), 2026-12-12 06:23:20

# 0x1414BF4FC

Control Flow Guard dispatch: loads a function pointer global into rax and jumps through the guard dispatch pointer
at 0x14154F230. The project flags do not enable /guard:cf, so a plain call through the pointer gives a direct
memory-indirect jump. In the Microsoft runtime range; not a game target.
