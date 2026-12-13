
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:19:23

# 0x14118AC60

Alloc-and-construct relative (0x20-byte object, vtable g_1417CB4D0, lazy default allocator). Everything matches except the
zero stores: retail writes immediate zeros to +0x08, +0x10 and +0x18, our build keeps a zero in edx. Same pattern as
1411A8470; part of the alloc family the coordinator asked lanes to pass over while the user decides. Released.

## 2r-s48u (claude-cloud-l2), 2026-12-13 16:33:03

# 0x14118AC60
Alloc-and-construct of a 0x20 object (vtable 0x1417CB4D0, two qwords and a dword, all zeroed), plain null return.
Not the 229 null-return family (alloc_null.py says so). The original zeroes with immediates (mov qword [rax+8], 0 first, then the vtable);
both the 1411D2D70 form (ctor with p08(nullptr) init, explicit null check) and the plain `return new (Alloc) T;` form
share one zero register instead, 4 bytes short. Probably needs a member type that blocks the shared zero (1411D2D70 had a bool at 0x18).
