
## 2r-7a4c (claude), 2026-12-22 12:59:39Z

# 0x140645B40 notes

Constructor of a 0x3D8-byte bar widget: base widget ctor 0x1401AFA50(this, name, parent), the empty inline string at +0x108 (capacity 0x800000000000000F), vtable 0x1416580B0, +0x130/+0x138 cleared; then two 0x140-byte child panels at +0x140 ("Left Cap") and +0x280 ("Right Cap"), each built with 0x1401AFA50(child, name, this) and vtable 0x1416338B0 (the panel class of 0x1405FC5E0); finally +0x3C0, +0x3C8 and the byte at +0x3D0 cleared.

Closest try (best.cpp) matches the bar part exactly; in the children the original stores the vtable before the string members and sets up the next call's arguments earlier. Explicit vtable-pointer stores (in either order, with an Init member, with pack(4)) do not reproduce that. The real source probably uses C++ classes with virtual functions, so the compiler emits the vptr store itself; that needs the panel and bar vtables declared slot by slot.
