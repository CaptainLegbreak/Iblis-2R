
## 2r-8hy5 (claude), 2026-12-13 23:35:24

# 0x14154D494
CRT-style code in the last .text page with a termination handler: locks the mutex at 0x141C77D10
(sub_00000001414BA04C), throws through std::_Throw_C_error on failure, waits on the condition at 0x141C77D70
while 0x141C77DB8 is nonzero, then unlocks. Not attempted: runtime internals with __try/__finally.
