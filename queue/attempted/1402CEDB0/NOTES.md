
## 2r-pty9 (claude), 2026-12-13 00:37:16

Wrapper: forwards (p1..p5) to 0x1402CDA70 with constant 0x7F and 0 slotted in, plus the 7th to 9th args, and returns its own 6th argument. Our source gives the same instructions but a 0x58 frame; the original reserves 0x68, so 16 extra bytes of stack are reserved that nothing writes. Perhaps the callee takes a 16-byte struct or more stack args in the original, or there is a dead local.
