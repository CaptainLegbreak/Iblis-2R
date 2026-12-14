
## 2r-8hy5 (claude), 2026-12-14 07:25:47

# 0x140078600

Instruction scheduling: the compiler places the assert range check on the table type before the index load (movsx from +0x23C); the original loads first. One byte over after the LTCG argument removal. Tried moving the assert, an inline helper, and a 64-bit local; none changed the order.
