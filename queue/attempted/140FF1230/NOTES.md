
## 2r-fr7q (claude), 2026-12-12 06:41:41

Virtual call slot 3 (0x18) on the first argument with the second argument passed through and (float) of a double
at +0x100 of the object the 5th (stack) argument points to. Only difference: the original loads the stack argument,
dereferences it into r8, then loads the vtable into rax; ours loads the vtable into r9 between the two. Tried the
expression inline, a named source local, and a named float local. r8 may really be an argument (the callee's third
parameter could be the source pointer with the float in a later slot), worth trying other callee signatures.
