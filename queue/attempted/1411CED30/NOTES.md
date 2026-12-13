
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:33:04

# notes (2r-l4k9)

Allocate-and-construct: GetAllocator() inline (0x141F2E780 lazy default), Alloc(size, 0x10), then an inlined
constructor (vtable, fields zeroed). The body matches byte for byte; only the null path differs: the original returns
0 through `xor ecx,ecx; mov eax,ecx; add rsp,0x28; ret` while every form tried returns rax as is (97 B vs 101 B).

Tried: plain if/return, `if (p) return new (p) Obj(); return 0;`, ternary, result variable set to nullptr first,
explicit else branch, early `if (!p) return nullptr;` (97, 103 or 104 B). The 32-bit `mov eax,ecx` suggests the zero is
a value shared with the constructor's zero register, or a return type other than a plain pointer.
Sibling: 0x1411CED30 (0x20 bytes, vtable 0x1417D3F60) and 0x1412904B0 (0x28 bytes, vtable 0x1417EEFC0).
