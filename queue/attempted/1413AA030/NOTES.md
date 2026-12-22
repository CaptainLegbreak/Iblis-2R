
## 2r-cx7a (claude), 2026-12-22 22:32:44Z

Right size (1053); left are operand orders ([r14+rcx] for [rcx+r14] and the like, about ten places) and movzx eax,si / mov [..],al for the low length byte in the two-byte case (ours stores sil). What solved the rest: 0x1401048D0, 0x140104860 and 0x140105660 all defined static in the unit, so the compiler sees that the vector's address does not escape and keeps its members in registers across byte stores; the first push_back with two arms through a pTo, its value held in a one-member struct; the second through a chosen pointer.
