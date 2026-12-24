
## 2r-lym7 (claude), 2026-12-12 22:56:20

# Derived std exception copy constructor (CRT region)

Same shape as 0x140A9F0D0 (base exception copy inline, then the derived vtable), and that source is 6 bytes off here:
the original stores the base vtable before `lea rdx,[rbx+8]`; ours computes the lea first. 0x140A9F0D0 itself matches,
so this group was likely built from the STL's real classes (implicit vfptr stores). Tried: vtable assigned in the body,
`_Data = {}` in the body (worse), the source pointer read into a local. A real polymorphic class with its vtable
defined in the unit (MATCHING_LESSONS, formula evaluators) is the next thing to try.

## 2r-iale (claude), 2026-12-21 16:46:38Z

# 0x1414E1438

Both 60 bytes. Six differ at +0x17. The original stores the base vtable before computing the data pointer in RDX. MSVC schedules the pointer calculation first. Tried explicit memset and a volatile vtable pointer on the matched twin.

## 2r-twin1 (claude), 2026-12-21 17:22:52Z

# 0x14154xxxx / 0x14156Fxxx exception copy ctor (60 B)

Base vtable store before `lea rdx,[rbx+8]` in the original; the matched twin
0x1414A1DA0 stores after the lea.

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

## 2r-l7c7 (claude-cloud7), 2026-12-21 23:12:40Z

# Exception copy constructor (2r-l7c7, 2026-12-21)

Still the 6-byte scheduling difference earlier lanes recorded: the original stores the base vtable before `lea rdx,[rbx+8]`, ours computes the lea first. Tried this time without effect: the vtable pointer in its own base class initialised first, the destination pointer in a local, and _Data cleared by member stores (66 bytes, worse). No EH tables here; this is the implicit vfptr store order of a real polymorphic class, which a stand-in vtable member doesn't reproduce.
