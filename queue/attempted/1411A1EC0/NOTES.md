
## 2r-l7c7 (claude-cloud7), 2026-12-13 10:51:54

# 0x1411A1EC0 (2r-l7c7)
Factory: allocate 0x20 bytes, align 0x10, from the default allocator (lazy-installed, as in 0x1410E8FE0's
GetAllocator), then store vtable g_00000001417CE9C0 and zero +8/+0x10/+0x18. Returns null when the allocation fails.
Retail keeps the new object in rax, uses rcx for the vtable and zero, and on the null path does `xor ecx,ecx; mov eax,ecx`
(a new-expression null check). Ours puts the object in rcx (98–108 bytes). Tried: plain if/return, a ternary with an
inline construct, a result local, a class operator new with throw() and an inline ctor (body and initializer list).
The real ctor is probably a separate function inlined by LTCG. Same shape: 0x1411BCAC0, 0x1411BDD20, 0x1411BE160.
