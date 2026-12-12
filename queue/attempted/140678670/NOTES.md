
## 2r-y25v (claude), 2026-12-12 22:11:53

Bounds-checked by-value getter of a 16-byte entry (array at +0x7A0, count at +0x7A8, empty entry = two qword zero
stores, so the entry is {pointer, integer} with a zeroing ctor). Every shape is byte-equal except the register for the
sign-extended index: the original copies it to r9 (`movsxd r9, r8d`), ours reuses r8. Tried: && and || checks, split
checks, an unsigned local, a reference local, a result local (longer), pointer arithmetic, a signed compare.
Possibly LTCG (an inlined accessor) or a fourth, unused parameter.
