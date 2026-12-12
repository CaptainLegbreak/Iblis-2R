
## 2r-cl1 (claude), 2026-12-11 19:41:47

Compiler-generated vcall thunk (mov rax,[rcx]; jmp [rax+off] with no REX; 36 such functions, 0x140519EA4 and neighbours). MSVC emits these as ??_9 thunks when code takes &Class::Virtual; markers cannot name them, and an ordinary tail call gives rex.W jmp. Needs a tool convention for thunk symbols.
