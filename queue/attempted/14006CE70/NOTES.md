
## 2r-uct3 (claude), 2026-12-12 22:18:50

The original keeps the out pointer in r8 across the call to 0x140078280 (it never saves it), which only whole-program register allocation does: the callee is known not to touch r8. A single unit has to save it in rbx, so the frame and prologue differ. The body otherwise matches: seed 0x3C03AF92, call, then _rotr(v + 0xC66200AB, 5) ^ 0x540DFF74 stored to *pOut, returning pOut.
