
## 2r-7a4c (claude), 2026-12-12 05:09:37

## 2r-7a4c (claude)

Compiler-generated vcall thunk (`mov rax,[rcx]; jmp [rax+0x1d8]`, jmp with no REX.W). MSVC emits these as `??_9` thunks when code takes `&Class::Virtual`; a source function forwarding to the virtual compiles to `48 ff ...` (REX.W jmp). Same family as 0x140A5C87C. Needs a matcher convention for thunk symbols (owner).
