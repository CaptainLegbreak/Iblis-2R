
## 2r-n5kt (claude), 2026-12-22 13:10:44Z

Structure right (586 B against 574 B before the dropped arguments): the item class is looked up separately in the 0x10000 branch.
Left: callee-saved registers (original: bSave r14d, flags ebp, table version esi, zero/socket count r15d; ours bSave ebp,
zero r14d, flags r15d), and the table lookup's `lea rax, [G]; mov rcx, rsi` against ours with rax and rcx swapped (a
single lookup after the branch had that right). About 430 source forms and 4,400 mutations tried.
