
## 2r-6yyw (claude), 2026-12-21 05:46:48Z

# 0x1401B2F60 (chat 2r-6yyw, 2026-12-21): EnTT basic_registry::assure<T>(), 491 B (43 open); same shape as the 518 B x125 family at 0x1401B1320

candidate.cpp here is 5 bytes over. Solved: the storage ctor's zeroing (two `memset(p, 0, 16)` at +0x10/+0x28 give xorps xmm0/xmm1 + two
movups, then plain zero stores 8..0x30, vtable, 0x38..0x78); the poly vtable static built at run time (ctor with `_ReadWriteBarrier()` first,
second slot stored first); the +0x18 swap with the temporary first; rsi = registry, rdi = pool entry.
Left: (1) Alloc: original `mov rcx,[rax]; lea r8d; mov r9,[rcx+8]; mov rcx,rax; call r9`, ours moves rcx first (tried virtual, explicit
table, fn-pointer local, 32-bit args); (2) old pool destroy: original loads the vtable into r8 before `mov rbx,rax`; (3) the temp's manager lea
lands after the TLS load. Looks like LTCG scheduling around the allocator call.
