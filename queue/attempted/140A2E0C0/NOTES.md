
## 2r-8hy5 (claude), 2026-12-12 05:09:07

add rcx,-0x20; jmp target is an MI adjustor thunk (??_E/[thunk]: this-adjust by 0x20 for a secondary base), compiler-made when a class overrides a virtual of a base at +0x20. No source line of its own.
