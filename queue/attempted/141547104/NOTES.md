
## 2r-pty9 (claude), 2026-12-12 22:57:15

Exception copy constructor (vtable at 0x1415E5A80 set, data zeroed, __std_exception_copy, then the derived vtable). The template that matched 0x1415303E0 and 0x140B18D70 is 6 bytes off here: the original stores the base vtable before `lea rdx,[rbx+8]`, ours after. Tried one class, base plus derived, base plus middle plus derived, and assigning in the body; none move the store. Probably an STL exception type (third-party), a real virtual class may be needed.

## 2r-iale (claude), 2026-12-21 16:46:38Z

# 0x141547104

Both 60 bytes. Six differ at +0x17. The original stores the base vtable before computing the data pointer in RDX. MSVC schedules the pointer calculation first. Tried explicit memset and a volatile vtable pointer on the matched twin.

## 2r-twin1 (claude), 2026-12-21 17:18:22Z

# 0x14154xxxx / 0x14156Fxxx exception copy ctor (60 B)

Base vtable store before `lea rdx,[rbx+8]` in the original; the matched twin
0x1415303E0 stores after the lea.

Tried source orders: member-init-list, statement body, volatile vtable store,
base/middle/derived class split and inline base copy ctor. All still emit
`lea rdx` before the store (6 B differ at +0x17).

New finding: `_ReadWriteBarrier()` between the base vtable store and the
`_Data` zero assignment keeps the store before the zeroing and the lea
(60 B, diff drops to +0x13). The only remaining difference is that the
compiler sinks `xorps xmm0,xmm0` after `mov [rbx],rcx`, while the original
has xorps first. This is a 6-byte swap of `0f 57 c0` and `48 89 0b`.
The original probably comes from a real virtual class whose vfptr store
is emitted by the compiler front end, not by source statements.
