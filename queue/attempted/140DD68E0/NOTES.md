
## 2r-8hy5 (claude), 2026-12-14 15:20:27

# 0x140DD68E0
Clamp and the store forwarding match. The tail differs only in registers: the original keeps the panel in rcx
for the 0x878/0x668 accesses and loads the settings pointer into rdx (result in eax), while MSVC here uses r8
and rcx (two bytes longer from REX prefixes). Locals, ternary and if forms all give the same code.
Released as register allocation.
