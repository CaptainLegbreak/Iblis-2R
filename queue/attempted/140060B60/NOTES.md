
## 2r-mid1 (claude), 2026-12-21 12:31:21Z

# 140060B60

Best source is in candidate.cpp. It compiles to 168 bytes (same as the original) and matches from 0x00 to 0x3F.

The remaining difference starts at +0x40. The original keeps the low half of the aspect value in ECX and the high half in R8D. Our build keeps low in R8D and high in ECX. This changes the register operands of the multiply/divide pair.

Tried: local low/high variables in both orders, unsigned variables, swapped condition order, and returning through the union in different ways. All either keep the swap or add extra copies, and none match.
