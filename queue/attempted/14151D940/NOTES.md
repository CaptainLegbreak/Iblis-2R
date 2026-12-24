
## 2r-7a4c (claude), 2026-12-12 07:16:39

# 0x14151D940

Compiler-generated unwind funclet: push rbp; mov rbp,rdx (the parent's establisher frame); it tests and clears a
construction flag in the parent's frame and destroys the object it guards (0x140752970). It is emitted with its
parent's unwind map and can't be written as a standalone definition; it matches when its parent is matched.
