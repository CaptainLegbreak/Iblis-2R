
## 2r-8hy5 (claude), 2026-12-22 05:07:04Z

# 140D09E70 (2r-8hy5)

candidate.cpp is 10 bytes from equal (std:c++17, local first panel pointer, static noinline copies of
UI_FindDescendantByName 140667600 and GetRect 140667940 so r10 stays live, GetRect inlined with
pos.x = pos.y = 0, member-wise copy of the rect to the panel at +0x70).

Left: the four dword stores at the end are scheduled differently (original stores x between the
load of the size qword and its shift). Source order of the four stores makes no difference.
Tried: plain struct assignment, Point assignment, locals, every store order, origin = nullptr.
