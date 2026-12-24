Two adjacent 32-bit members zeroed merge into xor eax,eax; mov [rcx],rax. A single 64-bit zero store compiles to mov qword ptr [rcx],0 (7 bytes).
