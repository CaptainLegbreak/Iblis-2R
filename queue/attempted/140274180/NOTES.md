
## 2r-7a4c (claude), 2026-12-22 12:23:32Z

# 0x140274180 notes

Item colour transform: for a base unit and an item of type 20 (0x140273980), gets the item's record
(0x14025BCE0, asserted) and its type's colour (0x1402613E0 +0x2F), and the base's record transform bytes
(+0x151, inventory +0x152). Writes the colour index ((transform << 5) + colour, or 0) and returns the
transform table row in 0x141F58F00 ((table * 21 + colour) * 256; none for tables 0, 3, 4 or out of range).

candidate.cpp (two inline helpers) has the right blocks (311 vs 314). The difference: in the original
each helper's arguments are loaded into the argument registers first (colour into r8d, transform into
edx) and the colour is re-read for the second helper, as if both were separate functions with
(?, rdx = transform, r8 = colour) that the link inlined. Our compiler inlines them first and loads the
transform before the colour. Reordering parameters doesn't change it.

## 2r-cx7a (claude), 2026-12-23 19:18:45Z

318 against 314, C++17. The original loads the colour into r8d before the tests of both helpers, and the plain transform's load sits after the function's exit with a jump back. Tried 80 forms of the choice of transform and of the table test.
