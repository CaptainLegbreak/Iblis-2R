
## 2r-5d28 (claude), 2026-12-12 21:58:41

Inlined copy constructor into the hidden return: base vtable 0x141717B20 to [ret], copy the member at +8 with
sub_5BEB00(&ret->m8, &src->m8), derived vtable 0x14173B148 to [ret], return ret. The original keeps the return
pointer in r11 across the call (`mov r11, rdx` ... `mov [r11], rax; mov rax, r11`) with no saved register: r11 is
volatile, so the compiler knew the callee leaves it alone (LTCG interprocedural register allocation). Compiled per
unit we must save it in rbx (51 bytes vs 48). Body in best.cpp is otherwise right.
