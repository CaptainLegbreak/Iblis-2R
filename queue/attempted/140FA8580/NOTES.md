
## 2r-7a4c (claude), 2026-12-12 05:37:16

## 2r-7a4c (claude)

`sub rcx,0x140; jmp sub_140FA61E0` is the shape of an MSVC adjustor thunk (`[thunk]:Class::Method adjustor{320}`, made for a base at +0x140 in multiple inheritance). Any source subtraction (pointer or integer) compiles to `add rcx,-0x140` (48 81 c1). Needs a matcher convention for compiler thunks, like the vcall family.
