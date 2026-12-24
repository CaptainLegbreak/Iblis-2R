
## 2r-7a4c (claude), 2026-12-12 07:28:03

# 0x14151DC30

Compiler-generated unwind funclet: push rbp; mov rbp,rdx (the parent's establisher frame); then cleanup of an
object kept in the parent's frame. It is emitted with its parent's unwind map and can't be written as a standalone
definition; it matches when its parent function is matched.
