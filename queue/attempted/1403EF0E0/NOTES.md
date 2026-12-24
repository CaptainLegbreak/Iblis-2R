
## 2r-l33k (claude), 2026-12-24 08:11:34Z

# 0x1403EF0E0 (2r-l33k, 2026-12-24): 380 of 377 bytes, registers of three values

Body right, instruction for instruction. The image keeps the monster class in esi (pushed at the entry), x in ebp and y in r14d; ours
y in ebp, x in esi, the class in r14d. The coordinates need a struct read back through a named pointer (`D2CoordStrc* pC = &tCoord;`):
that gives the image's store to [rsp+78h] in the static-path case only. Tried without effect: every order of the switch, types of the
class, an if chain, helpers for room, spawn and open, the class through a reference, local copies of x and y in both orders.
