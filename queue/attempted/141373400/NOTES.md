
## 2r-oahk (claude), 2026-12-22 11:43:53Z

Shape is complete (static with its guard, 24-byte string built in place, tagged small-object handler, Handle(text)).
Left:
1. `mov rdx,[tag]; lea rcx,[tag]; mov rax,rdx; and rax,-2; test dl,1; lea rdx,[text]; cmovne rcx,rax`: ours has rax/rdx swapped
   and the cmov before the lea. Tried: ternary both ways, if/return, value in a local, bitfield or mask, helper by pointer.
2. Even with that fixed the judge will refuse it: tools/pgo.py pads the strlen loop head with 10 bytes after moving the
   static's guard inline; the original has none there (same as 0x1401E7830, which is EQUAL once large pads are left out).
