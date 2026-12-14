
## 2r-7a4c (claude), 2026-12-14 00:01:28

# 0x140710300 (uninitialized copy of 0x20-byte entries: zeroed 3-pointer part, its copy call, then an int)

Closest: 4 bytes (candidate.cpp). Everything matches, including the original's dest-relative source addressing
(`sub rdi,rbx` after the empty check, source as [rdi+rbx]), which needed the byte delta written out after the
empty check. Residue: the int copy and the loop-end pointer use ecx/rcx in the original, eax/rax in ours.
Tried: unsigned value, a separate source pointer variable (118 bytes), reading the value through the delta
expression, and a pointer-returning copy callee. The plain loop forms (for/while, placement new with a copy
constructor) keep two induction variables (113/106 bytes, the latter with a null check).
