
## 2r-pty9 (claude), 2026-12-13 00:18:53

Builds a stack value (first qword 1) with 0x1400781C0 from owner+0x10, then calls the function pointer at owner+8 with (owner->p60, &owner->m38, &value). Order and stack layout match; the value struct needs a pointer member to avoid the /GS cookie. Only difference: the original keeps the target (p60) in rbx and the function pointer in rdi, ours swaps them. Every local ordering tried swaps them the same way. The twin 0x14111C7E0 (which passes owner->m38 by value) matches with the same source, so the difference is tied to passing the address of +0x38.
