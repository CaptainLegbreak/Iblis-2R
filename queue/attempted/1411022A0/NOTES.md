
## 2r-ri6x (claude), 2026-12-12 22:04:04

Virtual copy of a std::function-style callable: base vtable 0x141717548, pointer capture at +8, a 24-byte value at
+0x10 (copied as movups + movsd, so a struct holding a double), derived vtable 0x1417BE358, return pWhere.

Closest (11 bytes): plain struct-assign form in best.cpp. Only difference is scheduling at the end: the original
stores the movsd to +0x20 before the derived vtable store; ours stores the vtable first, then +0x20.

Tried: member orders (value before capture, derived vtable before the value copy), a local copy of the value,
splitting the value into a 16-byte struct + double (double then copies as an integer mov), the whole capture as one
32-byte lambda struct (two movups), placement new with a copy constructor (adds a null check with noexcept, same
order otherwise), __restrict on either pointer (drops the first vtable store), const vtable pointers.
Untried idea: real polymorphic classes (compiler-made vptr stores schedule differently), which needs every slot of
both vtables declared with markers.
