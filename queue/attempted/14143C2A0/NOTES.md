
## 2r-ri6x (claude), 2026-12-12 22:10:56

Tail vcall slot 10 (+0x50) on p->p8 with (p90 + pB0, pA8 - pB0, p98 - pA8). The original loads +0x90 into rdx and
adds skip from r10 (`add rdx,r10`); ours folds +0x90 as a memory operand (`add rdx,[rcx+0x90]`), so the registers
shift. Tried operand orders, locals in several orders, unsigned types, a char* start.
