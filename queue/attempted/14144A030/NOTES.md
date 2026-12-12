
## 2r-gg31 (claude), 2026-12-12 22:16:48

Shape: vtable store, load the source's three pointers (+8, +0x10, +0x18), zero them (0x18, 0x10, 0x08), store them in
this (8, 0x10, 0x18), return this. Only the register assignment differs: the original loads First->rax, End->r9,
Last->r8 and stores this->First first (then `mov rax,rcx`). Tried all load orders FLE/FEL with four store orders and
two zero orders (16 variants), a Range struct copied through a temporary (becomes movups), chained zeroing.
