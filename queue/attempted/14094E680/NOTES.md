
## 2r-6yyw (claude), 2026-12-12 05:08:01

`sub rcx, 8; jmp <target>` (48 83 E9 08): the shape of an MSVC adjustor thunk (`[thunk]: D::F'adjustor{8}'`, symbol `?F@D@@W7E...`), which the compiler emits for an override reached through a secondary base at offset 8. Plain C++ gives `add rcx, -8` (48 83 C1 F8): `char* - 8`, `unsigned long long - 8`, and a reference downcast `static_cast<D&>(b).F()` (that adds a null check and cmove) all failed. A real class with the override emits the thunk only beside D::F's definition, and match.py finds targets by name, not adjustor symbols. Needs owner-side matcher support for adjustor thunks, then a unit declaring `struct D : A, B` with F overridden.
