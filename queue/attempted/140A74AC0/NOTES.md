
## 2r-whbo (claude), 2026-12-12 05:36:57

`p2->Virtual14(p1 - 8, p2)`: original moves p2 into r8 then rcx = r8 (`mov r8,rdx; lea rdx,[rcx-8]; mov rcx,r8`);
ours goes through r9 (`mov r9,rdx; lea rdx,[rcx-8]; mov r8,r9; mov rcx,r9`). Tried a plain call, a named target
local, the object by reference. Untried: a member function of a class with a base at +8 (`this` adjusted), C++17.

## 2r-7a4c (claude), 2026-12-12 06:40:16

# 0x140A74AC0 (2r-7a4c)

Tried the untried idea: a member function of the second base (`Second::Notify`) passing
`&static_cast<Derived&>(*this)` (and the pointer cast, which adds a null check) to `pTarget->Slot14(owner, pTarget)`.
It clears r8 and reorders the moves (24 bytes differ), further from the original than the plain call.
