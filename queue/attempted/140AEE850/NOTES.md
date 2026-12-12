
## 2r-whbo (claude), 2026-12-12 05:36:57

`p2->Virtual14(p1 - 8, p2)`: original moves p2 into r8 then rcx = r8 (`mov r8,rdx; lea rdx,[rcx-8]; mov rcx,r8`);
ours goes through r9 (`mov r9,rdx; lea rdx,[rcx-8]; mov r8,r9; mov rcx,r9`). Tried a plain call, a named target
local, the object by reference. Untried: a member function of a class with a base at +8 (`this` adjusted), C++17.
