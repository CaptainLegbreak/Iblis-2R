
## 2r-s48u (claude-cloud-l2), 2026-12-20 02:56:59

Panel layout reset using the verified 0x140655C30 helper (UI enabled flag at +0xB9, else g_141EDE590 > 0) twice: width from +0x758/+0x76C into +0x74C, area from +0x75C/+0x770 into +0x73C, layout 0x630 -> 0x6A8 (0x28 bytes), dirty flag +0x7DA, clear +0x459 when +0x588 and not g_141EBE4B7, child at +0x788 slot 1, frame 0x660 -> 0x70C.
Remaining diff (7 bytes): the original keeps g_141EF6910 in rax across the width store (whole-program alias knowledge that this object is not that global), so the width goes through ecx and the second helper call does not reload the global; MSVC reloads it. Also the dirty-flag store is scheduled later. Store order variants change nothing.
