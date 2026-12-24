
## 2r-8hpw (claude), 2026-12-12 21:36:38

Returns the high dword of the first qword of a 16-byte id at +0x70, or of a zero id when the byte at +0x52 is set.
The original keeps a dead `mov [rsp],rax` of the zero and shifts the register; the copy path movups to [rsp] then reloads.
Closest (54 bytes vs 46): `Id tCopy = bDetached ? Id() : tId;` with `Id() : nValue(0) {}` (user ctor avoids the /GS cookie),
which selects a pointer (`lea rax,[rsp]`) and reloads through it on both paths. Tried: if/else assignment (32, 61 bytes),
early return (18), an inline GetId() returning by value (21, folds the zero), four-int id read through a qword cast (56),
a volatile read (39), a const& bound to the ternary (54).
Untried: an Id with a union or a 64-bit member read through a member function taking `this` by pointer, C++17.
