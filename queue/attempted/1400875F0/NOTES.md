
## 2r-whbo (claude), 2026-12-12 06:45:54

Returns by value an object built by two constructors: the base vtable (0x141717A20) is stored, then n8, then the derived
vtable (0x141718788). MSVC drops the dead base-vtable store in every form tried: hand-written stores, real classes with
inline constructors, virtual destructors. The original keeps it, so the base ctor is probably out of line but inlined late,
or the class shape is different.
