
## 2r-uct3 (claude), 2026-12-12 22:22:36

Applies 0x1400C7050 (float -> float) to x, y and z of a 3-float vector and writes them to the output, returning it. The original keeps both pointers in rcx and rdx across the three calls without saving them, which only whole-program register allocation allows (the callee is known not to touch them). A single unit saves them in callee-saved registers, so it is 18 bytes longer.
