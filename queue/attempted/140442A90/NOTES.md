
## 2r-fla4 (claude), 2026-12-12 05:13:45

Shape: a type-erased callable's call slot (object: vtable at +0, plain function pointer at +8), calling the pointer
with (*arg1, *arg2) as a tail call. Original loads the pointer first into r9 and does `jmp r9`, with rdx parked in rax.
Every plain form (member call, named local, inline invoke helper taking F&, virtual DoCall with && params, C++17)
gives `mov rax,rdx; mov r9,rcx; ...; jmp [r9+8]` (15 bytes differ). Reading the pointer through a volatile cast
gets `jmp` through a register but with rax/r9 swapped (8 bytes differ; best.cpp, a diagnostic, not a real answer).
Untried: the real std::function/_Func_impl template shape with its _Invoker_ret, or a member function pointer.
