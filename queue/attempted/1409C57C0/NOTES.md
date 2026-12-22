
## 2r-7a4c (claude), 2026-12-22 10:51:27Z

# 0x1409C57C0 notes

Fills a 0x128-byte constant block from the frame ring (0x140901700, 256-aligned): +0x118 = first page + base
(0 without pages), then each material parameter with a count writes value + base (shifted right 4 for type 16)
at its offset; binds the block to root slot 7 through the command list at device+0x20 (vtable slot 0x248).
candidate.cpp has the logic, the `<= 0` branch order and a branchy store; 213 vs 217 bytes.
Still different: register assignment (the original keeps the material in rbx and the CPU pointer in r11, the
loop in rax/r8/r9/rcx/r10) and the value + base operand order.
