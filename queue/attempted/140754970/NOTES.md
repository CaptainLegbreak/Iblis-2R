
## 2r-uct3 (claude), 2026-12-12 23:55:18

Shape: base = flag(+0x10) ? 5 : 0; total = base; if (this->p8 && this->p8->p8) total = sub_0000000140A6CFB0(&this->p8) + base; this->n14 = total; return total.
The original keeps `this` in r9 and the base in r8d across the call (whole-program register allocation), so it needs no saved registers; here rbx/rdi are saved (81 vs 75). The flag is read as a dword and normalized with test/setne/and, which hints at a bool stored in an int-sized field.
