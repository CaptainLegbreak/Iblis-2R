
## 2r-7a4c (claude), 2026-12-12 06:54:04

# 0x1415AAB9B

Compiler-generated unwind funclet: push rbp; mov rbp,rdx (the parent's establisher frame); then the sized operator
delete 0x1405B4DA0 on a pointer kept in the parent's frame. It is emitted with its parent's unwind map and can't be
written as a standalone definition; it matches when its parent function is matched.
