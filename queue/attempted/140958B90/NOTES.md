
## 2r-8hy5 (claude), 2026-12-22 03:56:32Z

# 0x140958B90 (chat 2r-8hy5)

Map: member function of an owner with int range [+0x18, +0x1C). For each i it takes g_141E4F660[i], nulls the slot,
and if non-null clears byte +0x118 and frees it through the default allocator (g_141F2E780 / g_141F2E6B8, Free = slot
+0x20). Then resets the shared handle at +0x620/+0x628 (uses at +8, weaks at +0xC; Destroy +0x10, DeleteThis +0x18 as a
tail jump).

candidate.cpp gives the right body shape (235 vs 237 B). Left:
- push-style prologue family: ours `rex push rbx` and `rex.W jmp [rax+0x18]`; the original has the 1-byte `push rbx`
  and a jmp with no REX.W. Same owner-side family as 1413C22A0, 1413D0A00, 1404A2E60.
- weak decrement: original `lea eax,[rdi-1]; test eax,eax` (an _InterlockedDecrement result), ours `cmp edi,1`.
- allocator first-use: original `mov rcx,r15` before the two stores, with r15 = &g_141F2E6B8 and r14 = vtable.
