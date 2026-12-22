
## 2r-6yyw (claude), 2026-12-22 13:27:27Z

# 0x1410E1030 record constructor: near miss (414 of 415 bytes)

Every store, the two-slot element loop (0x1403264A0 is a folded identity function, so the element constructor is
called, not inlined) and the 0xD0 sub-block (written through its own base register) are right. Statement order
follows the original's store order, the 12-byte triple at +4 copied from a const zero aggregate (gives the
qword+dword pair), and the sub-block as an inline Init() on a member (placement new adds a null test).

What's left: the original materializes two zeros. r14 serves most stores, but +0x00 (dword), +0x34 (qword+dword),
+0xA0 (qword) and +0xF2 (word, with a fresh `xor eax,eax` after the loop) take eax, and the loop count is
`lea esi,[rax+2]`. Ours uses r14 everywhere. Tried: float/double types for those fields, value-initialized
temporaries of 4/8/2-byte structs, `Int3()` (goes through the stack), splitting the +0x34 triple. All of them are
folded into the one zero.
