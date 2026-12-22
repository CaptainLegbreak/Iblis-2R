
## 2r-cl07 (claude), 2026-12-22 07:02:51Z

# 0x14067EEA0 notes (2r-cl07, Dec 22)

Factory for a 0x180-byte object: it allocates from g_141A87F18 (align 4), runs the shared base constructor sub_140657920(p, a, b) and sets the vtable g_14173FBA8. It sets the derived defaults (0xD0-0xF0 null, 0xF8 = true, 0x100/0x101 = 0/1, 0x102-0x110 zero), builds an empty string at +0x118 with sub_14005CDA0(p, g_1415F6C40, 0), then +0x140 = 0, +0x148 = -1, an inline-buffer string at +0x150 and +0x178 = -1. It returns the object, or null when the allocation fails.

candidate.cpp gets every instruction and the full size. Only the scheduling of the first few stores around the string-constructor arguments differs (we issue xor r8d / lea rdx before the 0xD0 store; the original interleaves them as d0, vtable, lea rcx, xor r8d, e0, lea rdx). The store order needed sub-objects: a header 0xD0-0xF8 whose constructor body sets 0xF8 then 0xD8, the 0x100/0x101 bytes as members with default initialisers, a pack(1) state object for 0x102-0x110 set in its constructor body, the vtable stored in an intermediate base, and `pMemory ? new (pMemory) T(...) : nullptr` for the null path. Tried moving the 0xD0/0xE0 initialisers into the header body and an int length; the argument scheduling did not move.
