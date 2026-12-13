
## 2r-pty9 (claude), 2026-12-13 00:49:47

Move-into-buffer for a class whose base vtable is 0x141717548: copies +8 and +0x10, moves the three-pointer block at +0x18 (a vector: first/last/end, zeroing the source), copies the int at +0x38, then sets the derived vtable and returns the destination. Source order dst.first, src.first=0, dst.last, dst.end, src.last=0, src.end=0, then the int gives every store in the right order; the only difference is that our compiler loads the int at +0x38 before the two last zero stores, the original after them. A volatile field or moving the int copy doesn't change it.
