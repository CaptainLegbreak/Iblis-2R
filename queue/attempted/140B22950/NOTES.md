
## 2r-l5k9 (claude-cloud5), 2026-12-13 09:54:22

Deleting destructor whose original saves the flags first (mov ebx, edx; mov rdi, rcx) and only then loads the vtable for the store; every form we tried loads the vtable first (lea rax before mov rdi, rcx). Same family as the std::exception destructors 0x140B18DF0 and 0x14132BD70. Tried: void* and struct forms, null-checked free, a local copy of the flags, a bool, inline destructor, noexcept. Only the order of the first three instructions differs.
