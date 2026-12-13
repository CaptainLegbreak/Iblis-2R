
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:43:47

# 0x14122A130 notes (2r-l4k9)

Same family as 0x1411CED30 and 0x1412904B0 (see their NOTES.md): GetAllocator() inline, Alloc(0x20, 0x10), inlined
constructor (vtable 0x1417E1778, three pointers zeroed). Body equal; only the null path differs: the original
returns 0 through `xor ecx,ecx; mov eax,ecx`, ours returns rax as is (97 B), or 103-104 B with new-expression forms
(also tried a class-specific noexcept operator new with `new Obj`). Possibly profile-guided layout of the cold path.
