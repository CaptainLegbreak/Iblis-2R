# notes (2r-l4k9)

Allocate-and-construct: GetAllocator() inline (0x141E3F510 lazy default), Alloc(size, 0x10), then an inlined
constructor (vtable, fields zeroed). The body matches byte for byte; only the null path differs: the original returns
0 through `xor ecx,ecx; mov eax,ecx; add rsp,0x28; ret` while every form tried returns rax as is (97 B vs 101 B).

Tried: plain if/return, `if (p) return new (p) Obj(); return 0;`, ternary, result variable set to nullptr first,
explicit else branch, early `if (!p) return nullptr;` (97, 103 or 104 B). The 32-bit `mov eax,ecx` suggests the zero is
a value shared with the constructor's zero register, or a return type other than a plain pointer.
Sibling: 0x14114A560 (0x20 bytes, vtable 0x1416E68A0) and 0x14120B960 (0x28 bytes, vtable 0x141701990).
