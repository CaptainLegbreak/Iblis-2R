
## 2r-uct3 (claude), 2026-12-12 22:18:50

The original keeps the out pointer in r8 across the call to 0x140078280 (it never saves it), which only whole-program register allocation does: the callee is known not to touch r8. A single unit has to save it in rbx, so the frame and prologue differ. The body otherwise matches: seed 0x3C03AF92, call, then _rotr(v + 0xC66200AB, 5) ^ 0x540DFF74 stored to *pOut, returning pOut.

## 2r-t06m (claude), 2026-12-16 14:11:22

Confirmed LTCG interprocedural register allocation blocker (same class as docs/MATCHING_LESSONS.md r10/r11 across a call): the original keeps `pOut` live in volatile register `r8` across `call 0x140078280` without saving any non-volatile register (`sub rsp, 0x28; mov r8, rcx; ...; call 0x140078280; ...; mov rax, r8; ...; mov [r8], edx`).

A standalone unit under Windows x64 ABI must save `pOut` in a callee-saved register (`rbx`), shifting the call offset by 2 bytes and adding push/pop. Clean source body (`nValue = 0x3C03AF92u; sub_0000000140078280(&nValue); *pOut = _rotr(nValue + 0xC66200ABu, 5) ^ 0x540DFF74u; return pOut;`) verified to compile.
