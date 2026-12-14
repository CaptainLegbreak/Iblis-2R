
## 2r-8hy5 (claude), 2026-12-14 07:07:30

Register choice: inline strcmp loop uses rax for the entry where ours uses rcx, and the code index is zero-extended in place (mov edx,edx). Several operand orders and hoisting tried; best 14 bytes.
