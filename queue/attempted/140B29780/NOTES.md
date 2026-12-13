
## 2r-gg31 (claude), 2026-12-13 00:12:15

Closest form: candidate.cpp. Instruction sequence matches; only register choice
differs: the original keeps the callback in rdi and the 0/1 result in rbx (setne bl),
ours swaps them (setne dil, one byte longer). Tried: ternary and != forms, a bool
local, a zero-shared result variable, a local copy of the callback, an inline notify
helper, an early return, and a member-function form.
