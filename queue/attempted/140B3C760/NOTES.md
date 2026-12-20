
## 2r-uct3 (claude), 2026-12-20 00:14:48

# 0x140B3C760 all bits set in [first, last) of an MSB-first bit array
- candidate.cpp is the same length (245) with 25 bytes off: the first-byte mask setup is scheduled differently
  (original: and dl,7 before shr rbx,3; movzx eax,r8b then and al,[mem]). Everything else is exact.
- Declaring the mask before the byte index (or as a byte-typed bit number) changes register use and drops to 206 bytes.
- Tried: mask-first operand order, a MaskSet helper, / and % in place of shifts.
