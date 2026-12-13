
## 2r-7a4c (claude), 2026-12-13 07:15:22

# Notes

Find the first item if its node list contains the current node. Everything matches except the order of
`mov rbx, rax` and the vtable load before the virtual call (original loads the vtable into rdx first).
Tried for/while loops, early returns and a void* return type for the callee: same one-instruction
scheduling difference.
