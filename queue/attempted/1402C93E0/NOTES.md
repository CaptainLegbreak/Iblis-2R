
## 2r-uct3 (claude), 2026-12-12 23:48:37

Shape: if the active slot index (byte at +0x70) is < 4 and that slot (u16 array at +0x28) is set, return; else find the first set slot (or 4), call sub_00000001402C8FD0(this, index) and store the index back.
The original keeps the object in r11 and the index in r10b across the call (whole-program register allocation knows the callee leaves them). A normal compile saves rdi/rbx (75 vs 74 bytes). Not reproducible here.
