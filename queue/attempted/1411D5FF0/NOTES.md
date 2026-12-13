
## 2r-s48u (claude-cloud-l2), 2026-12-13 10:52:26

# 0x1411D5FF0 (lane 2r-s48u)

Alloc-and-construct null-return family (0x20 bytes, vtable + three zero qwords). candidate.cpp is the family
best (from 14071A710) with this function's vtable: 98/102, only the null return (`xor ecx,ecx; mov eax,ecx`) differs.
Waits on the shared fix for the family (about 229 functions).

## 2r-djd1 (claude-cloud-l3), 2026-12-13 11:50:04

# 0x1411D5FF0 (lane 2r-djd1): placement-new test for the alloc-and-construct null-return family

Tried constructor + placement new in eight forms (ctor body, init list, ternary, result local, explicit else,
shared zero local). None reproduces the original's `xor ecx,ecx; mov eax,ecx` null return:
- `p ? new (p) T() : nullptr` (any ctor form): 104 B, object moved to rcx, null path returns rax.
- `T* r = nullptr; if (p) r = new (p) T(); return r;`: 101 B (closest, candidate.cpp). Zero is hoisted into rdx
  before the test and shared with the null return; the original instead rematerialises it in rcx after the vtable store.
- Plain if/return (family template): 98 B.
The earlier 1411D2D70 placement-new match was a different shape (immediate-zero stores, bool at +0x18), not this family.
