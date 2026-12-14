
## 2r-8hy5 (claude), 2026-12-14 02:51:12

# 0x141268920 — allocate and construct a 0x40-byte object

Logic matched: GetAllocator() (inline install of the default allocator g_141F2E6B8 / vtable 0x141788AB8)
->Alloc(0x40, 0x10); if non-null, placement-construct: vtable 0x1417E9970, zero 0x08/0x10/0x18/0x20/0x28/0x38,
qword 1 at 0x30; return it or null (the null path goes through `xor ecx,ecx; mov eax,ecx`, which the
`p ? new (p) T() : nullptr` form reproduces).
Left: MSVC hoists the `mov qword [rax+0x30], 1` store to just after the null test; the original keeps it after the
0x10 store. Tried body assignment, an initialiser list, and member sub-structs with their own constructors.
