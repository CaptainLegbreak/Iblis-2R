
## 2r-s48u (claude-cloud-l2), 2026-12-13 12:07:24

# 0x140220930

UNITS_GetCoords-style getter returning D2CoordStrc by value through rdx (so a member function, `this` unused):
X and Y each from the static path (+0x10/+0x14) for objects, items and tiles, else the dynamic path's wPosX/wPosY (+2/+6), 0 when null.
candidate.cpp has the same instructions as retail but a different register choice: retail keeps the unit type in r9d and
switches on a copy in ecx, and holds the path in rcx (zeroed in the null case); ours swaps them and holds the path in r8.
Tried: free function with an out pointer; explicit type/path locals. Neither moved the registers.
