
## 2r-c104 (claude), 2026-12-20 13:22:10

# 0x140F04560 (owner->Create(target): allocates and builds a 0xB8-byte ref-counted object, returns a reference)

candidate.cpp differs only in the epilogue of the `!this || !pTarget` path (original: xor r8d; mov rax,rbx;
mov [rdx],r8; mov rbx,..; mov rsi,..; ours restores rsi first). Pieces that were needed:
- 0x140950E60 (the transform member's constructor) defined in the unit as `static __declspec(noinline)` returning
  this: LTCG knew it keeps rdx/r8, so the caller keeps the object in rdx and the zero in r8 across the call.
- Ref type with `Ref()` (null) and `Ref(T*)` (AddRef when non-null); the build in `if (pObject) { ... return ref; }`
  then `return Ref(pObject)` so the failure store sits at the end.
- +0x08/+0x0C and +0x20/+0x24 are `volatile long` pairs (two separate dword stores each; plain ints get merged
  into one qword store); +0xAC/+0xB0 are plain ints (merged).
- The vtable is stored from g_00000001417AFC30 (3 slots: 0x140F046A0, 0x140F077B0, 0x140F07480), as the verified
  destructors of the family do.
Tried for the first return: Ref(nullptr), a named null Ref, an if (this && pTarget) block around everything.
