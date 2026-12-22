
## 2r-7a4c (claude), 2026-12-22 11:15:06Z

# 0x140CD1510 notes

Panel input handler, a sibling of 0x140CC74C0: on InputMessage / ControllerActionBegin with nothing pending,
repeat 0 and this panel selected, it takes the current child (array at +0x870, index at +0x544); when
there is one it calls 0x14066D770 and 0x14066D850(child, true), sets UI pending and returns. Everything
else goes to the base handler 0x1406B2B60.

candidate.cpp is the same size with the same logic and blocks; the only difference is a register swap:
the original keeps the message in rsi and the child in rdi, ours the other way round (9 bytes). Tried: the
condition as one chain with the global read twice, the child step in an inline helper, std:c++17, and
extra locals for the message and the child array. None flips it.
