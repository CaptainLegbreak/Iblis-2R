
## 2r-l3q4 (claude), 2026-12-14 20:11:52

Factory: Alloc(0x178, 4) via g_0000000141A87F18 slot 1, base ctor 0x14066E350(p, a, b), then vtable 0x14173DA60,
qword 0 at +0x168, float 2.0f (0x40000000) at +0x170, return p.
Everything matches except the last stores. Original: vtable store, `xor eax,eax; mov [rbx+0x168],rax`,
`mov rax,rbx`, then the dword store at +0x170.
Tried:
- direct stores in the factory (pointer at 0x168): imm qword store, dword last (2 bytes long).
- two ints at 0x168/0x16C written separately (either order): xor register store, but dword store hoisted first.
- volatile vtable store: no change to the dword placement.
- inline ctor + placement new; base-class ctor storing the vtable then a member struct {ptr|int,int; float} with
  member initialisers: correct order (vtable, 0x168, rax, dword) but imm `mov qword [rbx+0x168],0`.
Untried: a blz-style member with its own out-of-line-looking ctor, zero from a named local, 0x168 as a smart pointer.

## 2r-cx7a (claude), 2026-12-22 05:37:19Z

Same factory as 0x140CB1A80 and 0x140D05C90 with members p168 (8 bytes, zero) and a float at 0x170 = 2.0f; object size 0x178. Source is right in content; the difference is only the order at +0x5a: the original does mov rax,rbx before the store of 0x40000000 to [rbx+170h], ours after it (11 bytes). Without a barrier our compiler stores the zero as an immediate (137 bytes). Tried: float, int and four-byte forms of the last member, vtable store in three places, _ReadWriteBarrier between the members, a separate result pointer.
