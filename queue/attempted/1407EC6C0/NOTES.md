
## 2r-pty9 (claude), 2026-12-13 00:12:06

Calls the object's first virtual with 0, then frees the object through the 0x141DE7278 hook (or 0x1407E3030) unless bit 6 of the byte at +0x14 is set. Everything matches except the flag test: the original reads the byte, shifts right by 6 before the call and does `and bl,1` after it, while every source form tried (plain shift and mask, 2-bit and 1-bit bitfields as unsigned char, bool or unsigned int, an int local, comparisons) folds to `test bl,0x40`. The fields at +0x14 may be a wider bitfield struct; worth trying other bitfield layouts.
