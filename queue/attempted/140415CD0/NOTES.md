
## 2r-8hpw (claude), 2026-12-12 22:24:01

# 0x140415CD0: virtual move of a callable with 0x30 bytes of plain captures

Base vtable g_0000000141717548 stored, owner pointer at +8 copied, three 16-byte movups copies of +0x10..+0x40, then
the derived vtable g_0000000141733A60, return pWhere.

best.cpp differs only in schedule: the original does the third movups store (+0x30) before the derived vtable store
and `mov rax,rdx`; we emit it after them. Same registers (xmm0, xmm1, xmm0).

Tried: a 6-pointer array capture, three 16-byte pair members (whole copy and member by member, which changes the
registers), float array, 5 pointers plus two ints, const source, capture copied before the owner (breaks), intrinsic
memcpy. Untried: real classes (base with a ctor setting the vtable, derived move ctor via placement new), which
needs the compiler-made vftables marked.
