
## 2r-uct3 (claude), 2026-12-20 00:09:06

# 0x1408D8210 camera settings constructor (defaults, identity rotation from 0x14165BDC0, exposure = 0.18 / (2^EV * 10 / 65))
- candidate.cpp (body assignments in the original's store order, exposure set through an inline setter) is 231 vs 230:
  every store, constant and the powf call are right. Only difference: the flag byte at 0x118 is stored as an immediate 0,
  where the original stores al from the shared xor eax,eax (one byte shorter).
- All-default-member-initializer forms put the 0x100 store first (byte then uses al, but order is off).
- Tried: member object for flag+rotation, int:8 bit-field, unsigned char, an int zero local, three statement orders.
