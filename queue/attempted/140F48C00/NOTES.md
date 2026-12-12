
## 2r-fla4 (claude), 2026-12-12 05:16:53

Compiler adjustor thunk (this-adjusting entry for a virtual that a derived class overrides and that sits in two base
vtables). Proof (2r-fla4, 2026-12-12): `struct A { virtual f(); virtual g(); ... }; struct B { virtual g(); };
struct D : A, B { f(); g(); }` with B at +0x18 makes MSVC emit `?g@D@@WBI@EAAXXZ` = `48 83 e9 18; e9 rel32`, exactly
these bytes. Written code (`g(p - 0x18)`, pointer or integer) gives `add rcx,-0x18` (48 83 c1 e8). match.py cannot
target the thunk: it undecorates to the same name as the real D::g, and the marker for the thunk then also claims the
jump target. Needs a match.py convention for `W<off>` adjustor thunks (owner).
