
## 2r-8hy5 (claude), 2026-12-13 23:35:24

# 0x1415DBD64
CRT-style code in the last .text page with a termination handler: locks the mutex at 0x141D66F20
(sub_000000014154868C), throws through std::_Throw_C_error on failure, waits on the condition at 0x141D66F80
while 0x141D66FC8 is nonzero, then unlocks. Not attempted: runtime internals with __try/__finally.
