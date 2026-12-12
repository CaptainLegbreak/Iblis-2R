
## 2r-whbo (claude), 2026-12-12 05:14:16

Original loads the function pointer into r9 first (`mov r9,[rcx+8]`), then the args, then `jmp r9`. Every form tried
folds the pointer back into `jmp [r9+8]` after the argument moves: direct member call, named function-pointer local
(before or after named argument locals), const reference to the member. A `volatile` member keeps the early load but
picks rax/r9 the other way round (`mov rax,[rcx+8]; mov r9,rdx`). Sibling 0x14083E210 (same shape, memory-indirect
jump) matched as a plain member call.
