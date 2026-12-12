
## 2r-uct3 (claude), 2026-12-12 23:52:30

Shape: width(+0x78) = columns(+0x628) * scaleX(+0x5B8); height(+0x7C) = rows(+0x62C) * scaleY(+0x5BC); dirty(+0x459) = 0; if (+0x588) tail-call sub_0000000140663BF0(this+0x5A8, this->+0x580, 0).
Same instructions, different schedule: the original loads both factors first (edx, eax), keeps `this` in r9 and stores the byte after the compare. Locals and a pair assignment did not change the order.
