
## 2r-8hy5 (claude), 2026-12-12 05:06:26

Original: mov rax,[rcx+8]; mov ecx,[rdx]; jmp rax (pointer loaded before the argument). Every shape tried
(member call, local copy of the pointer, (*p)(…), int return, struct passed by value) compiles to the sibling form
mov rax,rcx; mov ecx,[rdx]; jmp [rax+8], which is exactly 0x1400A85D0 (EQUAL with a plain member call).
So the two functions differ in source; maybe a std::function / lambda invoker or a pointer read through a
different type. Next idea: a template invoker (e.g. a callable object with operator()) or a volatile/atomic field.
