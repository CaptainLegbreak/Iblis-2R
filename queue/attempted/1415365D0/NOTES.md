
## 2r-8hpw (claude), 2026-12-12 21:31:59

`if (pSource && nState == 1) (*Get())->Notify(pSource);` (vtable slot 2). The original does NOT tail-call the virtual
(`call [rax+0x10]; nop; add rsp,0x20; pop rbx; ret`) and loads rcx/rax before rdx; ours turns it into `jmp [rax+0x10]`
with rdx loaded first (50 bytes against 45). Something keeps the frame alive in the original.
Tried, all tail-call: member function, destructor, Get as a member taking this, a variadic Notify, a bool return, a named
listener local, Notify taking `void* const&` (passes the address instead).
Untried: a by-value or reference RAII local/lock around the call, Get returning a smart pointer by value, C++17.
