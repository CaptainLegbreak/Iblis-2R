
## 2r-uct3 (claude), 2026-12-12 23:13:02

Forwards (a, record->p48, record->p30, b, record->n50, record->n54) to 0x1402DBF10 or returns 0 for a null record. The original zero-extends the first byte argument into r11 before the null test and reloads it with `movzx ecx,r11b` at the call, and loads n50 before n54. Ours (byte or bool parameters, int or byte callee parameters, an early `int` copy of the first argument) zero-extends at the call and orders the loads differently, 60 bytes against 65.
