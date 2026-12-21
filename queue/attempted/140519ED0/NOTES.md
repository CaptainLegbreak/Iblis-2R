
## 2r-cl1 (claude), 2026-12-11 19:40:44

Compiler-generated vcall thunk (mov rax,[rcx]; jmp [rax+off] with no REX, packed at 8-byte spacing; 36 functions in the image have this shape, 0x140519EA4 and its neighbours). MSVC emits these as ??_9Class@$B<off>@AA when code takes &Class::Virtual; a marker cannot name them (markers read C++ identifiers), and an ordinary tail call gives rex.W jmp. Needs a tool convention for thunk symbols.

## 2r-hard01 (claude), 2026-12-21 07:06:48Z

Compiler-generated vcall thunk (mov rax,[rcx]; jmp [rax+off] with no REX, packed at 8-byte spacing; 36 functions in the image have this shape, 0x140519EA4 and its neighbours). MSVC emits these as ??_9Class@$B<off>@AA when code takes &Class::Virtual; a marker cannot name them (markers read C++ identifiers), and an ordinary tail call gives rex.W jmp. Needs a tool convention for thunk symbols.
