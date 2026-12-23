for _n in 'rax rbx rcx rdx rsi rdi rbp rsp r8 r9 r10 r11 r12 r13 r14 r15 eax ecx edx'.split(): globals()['UC_X86_REG_'+_n.upper()]=_n
