
## 2r-whbo (claude), 2026-12-12 05:16:07

Delegate call: `rax=[rcx+8]; rcx=[rcx+0x18]; xmm2=[r8]; jmp rax` (pfn, then bound object, then the float, then jump).
Plain member call, named locals (pfn, object), const float& parameter under C++17 all load xmm2 first and fold the
jump to memory-indirect. A volatile pfn member gets the pfn load first, but xmm2 is still loaded before rcx, also with
p18 volatile. Same family as 0x1408C5F30 (early pfn load into a register).

## 2r-7a4c (claude), 2026-12-12 06:38:27

# 0x140929640 (same family)

Register-jump callback family (see 0x14120A2F0, 0x1401121B0): the original loads the function pointer at +8 into r9
first and ends with `jmp r9`. A plain call through the struct field, a typedef, and an inline template helper that
takes the pointer as a parameter all give `jmp [r9+8]`. A function pointer that arrives as a real parameter does
give the register jump (0x14154815C), so the original may pass the pointer through an out-of-line or LTCG-inlined
helper.
